# PCVR Beta 2 release validation

Native build: PCVR-29-HandFit, SHA256 `07ad7d4089716d3cac562603431b68c7e27ae8e02889d1ef80e69be42256d08d`.

The full portable public source rebuilt successfully: zero errors, 578 existing warnings. Optimized and ASAN hand-fit tests each passed 3,142 cases, covering exact neutral transforms, physical handedness, repeated handoffs, persistence, independent resets and menu bounds. The owner explicitly accepted per-hand tuning/handoffs after testing this native build. The additional telemetry layout correction changes only launcher Python code.

The PCVR-28 baseline had an owner-reported freeze-free session of about 38 minutes, normal exit and working checked buttons. The companion-cube incinerator and unfinished A14 Advanced checks remain unverified. No all-controller, all-campaign-variation, universal stall fix or fixed-FPS claim is made. The portal-camera fallback recorded no activation event in that run.

Private generated retail-derived geometry, logs, saves and personal calibration are excluded. Owned-asset generators run locally. Existing licences and credits are retained. The runtime ZIP includes checksums; source code is in the companion source ZIP. Prior releases and the separate Frame Heavy Petting build remain available.
