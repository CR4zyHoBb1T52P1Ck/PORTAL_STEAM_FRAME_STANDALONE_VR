# Portal VR â€” PCVR Beta 2

**Physical buttons, commentary progress, full silent logs and independent gun fit for each hand.**

Thank you to everyone watching, testing, sharing and supporting this project. The latest owner run was a normal-exit session of about 38 minutes with no reported long freezes. Physical buttons worked wherever checked, and an earlier run completed the campaign. It is exciting to get this much hands-on interaction working throughout Aperture.

## What changed since the first PCVR release

- **Physical small red buttons:** light palm or portal-gun contact now reaches Portal's native interaction path, including its cap animations and real puzzle outputs. The reader handles the stock parented moving pedestals, unparented buttons, rotating/sliding controllers, multiple native controllers sharing one cap, and multi-action escape-button output lists. Pressing does not bypass native reach, visibility or puzzle state.
- **Responsive contact:** qualified contact no longer requires an extra sustained-contact dwell. Button-only tolerances and a small recheck allowance reduce missed input between samples. Held-contact/cooldown and serial-handle guards remain active. These options live under World interactions â†’ Hand contact.
- **Developer-commentary progress in VR:** the lightweight tracked progress overlay is now included. It is a custom presentation; the original native art/HUD layout is not reproduced in full.
- **Independent physical left/right gun fit:** open Gun â†’ Gun position and per-hand fit, then Left hand gun fine tuning or Right hand gun fine tuning. Each hand gets forward/back, right/left, up/down and pitch/yaw/roll. Translation steps are 1 mm and angle steps 1 degree. Profiles follow physical hands across gun handoffs and handedness settings. Each page resets independently.
- **Existing fit preserved:** new per-hand offsets are additional to the common gun calibration and start at zero. Existing gun/grab-point settings remain the baseline, so a good right-hand fit is not changed just to adjust the left. Saved settings are preserved on update.
- **Portal-entry camera mitigation:** inside a qualified linked portal, a protective head hull caught on the rim can fall back to a second native trace only when the actual eye path is completely clear. Normal walls and exit-side obstacles retain blocking; native player hulls, portal travel and funneling are not replaced.
- **Launcher layout:** telemetry starts beneath the access controls after the window finishes layout, reserves space for the buttons, and adapts when resized. The divider remains adjustable; copy, search and scrolling remain available.
- **Better diagnostics:** completed-call stall timings distinguish rendering, texture submission, pose/action waits, contact/input work and gaps outside the VR update. Long runs retain complete local compressed logs plus short snapshots, rather than silently losing early events to a 1 MiB tail. Existing logs must be archived before a new Play resets them. Logging stays silent and local; there is no automatic upload, watchdog kill or game-session deadline.

The established tracked hands/fingers, fitted Chell body, animated gun-shell contact and firm two-handed support grip, handoffs, shoulder holsters, physics carry/throw/push options, crosshair/last-shot colours, movable VR menus, calibration/comfort settings, per-eye render/MSAA/spatial-upscaling options and themed diagnostic launcher remain included. The full feature guide is in the launcher documentation and the first PCVR release notes.

## Acceptance and remaining limits

The release contains PCVR-29-HandFit: the owner-played PCVR-28 interaction/rendering baseline plus zero-neutral per-hand controls. Per-hand fitting has CPU/ASAN coverage for neutral transforms, handedness/handoffs, persistence, independent resets and bounded menus. The owner then tested PCVR-29, confirmed the tuning and handoffs feel great, and explicitly accepted the new per-hand controls. This does not imply exhaustive coverage of every slider combination.

- The companion-cube incinerator physical button was deliberately left untested. No companion cube needed to be harmed for this release.
- `testchmb_a_14_advanced` was not completed, so its remaining physical-button coverage is unverified. Other checked buttons worked in the owner test; every left/right/gun/reload variation was not exhaustively tested.
- No long freezes were reported in the latest PCVR-28 run; this is not a universal performance or hardware-stability guarantee. Passive logs still show brief startup/loading pauses, and portal-view performance varies. No MSAA/resolution reduction is required by this update; optional spatial upscaling is not DLSS.
- The scoped portal-camera fallback recorded no activation events in that run, so its runtime benefit is not established from those logs alone.
- The portal-world gun can remain rigid relative to its first-person front recoil animation. Estimated body/finger contact is an approximation. Experimental localized skin/jiggle and full physical self-collision are not newly qualified as complete features.
- Native demos and spectator/free-camera tools remain available, but **custom VRIK/finger-pose theatre replay is still a stretch goal**. Independent simultaneous two-object carry is also not claimed complete.

## Install or update

Download the runtime ZIP, extract it once, open `Launch-Portal-PCVR-Silent.vbs`, select your owned Windows Portal folder and choose Install/update. Follow setup checks, then explicitly choose Play. The installer generates gun/hand/shell assets locally from your owned Portal copy, backs up replaced files and preserves existing preferences. Close Portal yourself before installing; a running game is never force-closed.

For the new fit controls, change only the hand you want to tune, hand the gun back and forth to compare, then reset that hand's page if needed. A fresh download uses generic defaults; no developer's personal calibration, saves or logs are included.

## Platform, credits and support

This is a dedicated Windows PCVR/OpenVR/SteamVR update, primarily owner-tested with Valve Index. It does not update or claim acceptance on standalone Steam Frame. The separate Heavy Petting/Contact55 Frame release stays available while Frame hardware repair/RMA remains unresolved. Portal 2 is a separate project.

Existing credits, licences and notices are preserved. Built on BowmanFox/portal1vr and its Portal2VR/L4D2VR ancestry, with DXVK/dxvk_l4d2vr, OpenVR, MinHook, Snapdragon GSR and Valve Source SDK work. Portal belongs to Valve. Retail game files and privately generated geometry are not redistributed.

[Development videos](https://www.youtube.com/@DevDoesDevThings) Â· [Ko-fi](https://ko-fi.com/devdoesdevthings) Â· [Feedback/issues](https://github.com/CR4zyHoBb1T52P1Ck/PORTAL_STEAM_FRAME_STANDALONE_VR/issues/new)
