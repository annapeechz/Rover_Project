#pragma once
// =====================================================================================================================
// TeamXB4 CHANGES (kit 04)
//   Fix 14 (19 Dec) [XB4 Fix 14]  Double-tap STOP: two firm knocks on the box while the rover drives -> the same STOP as the
//                                 phone's BRAKE button (mission PAUSED, Resume from the phone). No route logic changed.
// Status: Fix 14 / 14b tested on the rover 19 Dec - 3 of 3 double taps stopped it (threshold 9, Zone 1 B -> C).
// =====================================================================================================================
//
// TapStop - two knocks on the box while the mission runs = STOP. Uses the same signal as TapStart.h: the BNO055
// gravity-removed linear acceleration magnitude (m/s^2), read up to 100 times per second.
//
// Why a separate class (TapStart listens only while the rover STANDS): while driving the ground shakes the box.
// Log mis_001_3 (19 Dec), peak per 250 ms while driving straight: median 2.8, 99 % below 7.7, highest 17.4 m/s^2.
// So a tap here must be much stronger than driving noise, short, and come as exactly the pattern "knock - knock":
//   * a pulse = the signal rises above thr (default 9 m/s^2) and falls below 45 % of thr within kMaxTapMs (250 ms);
//     anything longer (bump on a kerb, lifting the rover, rough ground) is not a tap
//   * the 1st knock needs kQuietMs (300 ms) without any pulse above 80 % of thr before it (rough ground = no quiet)
//   * the 2nd knock must start kMinGapMs..kMaxGapMs (200..1000 ms) after the 1st; closer = one rattle, reset
// thr = 0 switches the double-tap stop off (/mis/set?tsg=0).
#include <stdint.h>
#include <math.h>

class TapStop {
public:
  // [XB4 Fix 14b] widths / gaps like TapStart (kMaxTapMs 250, kMinGapMs 200): the main loop reads the IMU only once per pass and a
  // pass can take 100-150 ms, so a 20 ms knock is seen as 1-2 samples up to ~150 ms apart (80 ms rejected every knock -> no stop)
  static const uint32_t kMaxTapMs = 250, kMinGapMs = 200, kMaxGapMs = 1000, kQuietMs = 300;

  // newSample: a new IMU sample arrived; amag: |linear acceleration| m/s^2; allowed: the mission drives (else idle)
  // returns true ONCE when the double tap is complete
  bool update(uint32_t ms, bool newSample, float amag, bool allowed, float thr) {
    _pulseDone = false;
    if (!allowed || thr <= 0.0f) { _reset(ms); return false; }
    if (!newSample) return false;
    if (amag >= 0.80f * thr) {                                        // loud sample (80 % of thr; 60 % blocked 1 in 3 knocks at thr 10): clusters < 40 ms apart
      if (ms - _clLast > 40) _clPrevEnd = _clLast;                    // a new cluster starts: remember where the previous one ended
      _clLast = ms;
    }
    if (_n == 1 && !_high && ms - _firstMs > kMaxGapMs) _n = 0;       // the 2nd knock did not come in time
    if (!_high) {
      if (amag >= thr) { _high = true; _riseMs = ms; _peak = amag; _quietBefore = ms - _clPrevEnd >= kQuietMs; }
      return false;
    }
    if (amag > _peak) _peak = amag;
    const uint32_t w = ms - _riseMs;
    if (w > kMaxTapMs) { _high = false; _n = 0; return false; }      // too long: a bump / lifting, not a knock
    if (amag > 0.45f * thr) return false;                             // still high
    _high = false; _pulseDone = true; _pulsePk = _peak; _pulseW = w; _pulseMs = _riseMs;   // one short knock
    if (_n == 0) {
      if (_quietBefore) { _n = 1; _firstMs = _riseMs; }               // 1st knock only after a quiet moment
      return false;
    }
    const uint32_t gap = _riseMs - _firstMs;
    _n = 0;
    return gap >= kMinGapMs && gap <= kMaxGapMs;                      // knock - knock: STOP (too close = rattle, too late = new start)
  }
  // the last finished knock (for the log / serial): peak m/s^2, width ms, rise time
  bool pulseDone() const { return _pulseDone; }
  float pulsePeak() const { return _pulsePk; }
  uint32_t pulseWidthMs() const { return _pulseW; }
  uint32_t pulseMs() const { return _pulseMs; }
  uint8_t knocks() const { return _n; }

private:
  void _reset(uint32_t ms) { _n = 0; _high = false; _clLast = _clPrevEnd = ms; }   // just allowed: the next 300 ms count as not quiet
  uint8_t _n = 0; bool _high = false, _quietBefore = false, _pulseDone = false;
  float _peak = 0, _pulsePk = 0;
  uint32_t _riseMs = 0, _firstMs = 0, _clLast = 0, _clPrevEnd = 0, _pulseW = 0, _pulseMs = 0;
};
