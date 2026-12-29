# Known Limitations & Verification Gaps

As of **29 Dec 2026**

## Transforms & Trig Helpers (`nfoc_transforms.*`)
- **Round-trip blind spots:** `park_inv(park_fwd(x)) == x` verifies orthogonality b/w the two functions, but not the sign convention. A shared sign flip on `theta` or `sin_theta` can still pass round-trip tests and cause misaligned torque on HW.
- **No KCL/phase-fault check:** `nfoc_clarke_fwd` does not assert whether `a + b + c` are withing a KCL tolerance (open/disconnected phases won't be flagged)
- **Floating-point range:**
	- `nfoc_wrap_angle_pi` uses `fmodf` and `float` inputs, so very large accumulated angles would lose precision 
	- `sinf`/`cosf` are host/FPU-oriented rather than fixed-point LUT/CORDIC.
	- Not using **Q-format** yet

## PI Controller (`nfoc_control.*`)
- **Clamping anti-windup freeze quirk:** We are evalutationg saturation against `raw_out = K_p * error + clamp(integrator_mem + K_i * dt_s * error, integ_min, integ_max)`. A large step in the opposite direction can slam `raw_out` past the opposite rail and temporarily freeze unwinding.
- **No back-calculation optioin**
- External error signal and keeps mutable config/state separate from `const` tuning parameters
