# Building PCVR Beta 2

Run Build-PCVR.cmd from this pcvr folder with Visual Studio C++ desktop/x86 tools, MSBuild, Windows SDK and DirectX SDK/import-library environment available. The script discovers Visual Studio, uses v145 on VS 18 or accepts a toolset argument, directs TEMP/TMP/build output below this folder and disables post-build deployment. Prefer a project drive with sufficient space. Actual DLL output is Build/bin/d3d9.dll despite the inherited TargetPath warning. No game is installed/launched by building.

This is the complete qualified PCVR native source, not a stale Frame patch reconstruction. All translation units rebuild together because Settings has additional per-hand fields. Do not apply the legacy root Frame patches. MinHook compiles from included C sources. Existing upstream libraries/licences remain included.

Runtime assets are in the separate runtime ZIP; source builds do not include generated retail-derived models/BVH. Tests/handfit29.cpp covers neutral transforms, physical handedness/handoffs, persistence, reset isolation and menu bounds; compile with C++17/NOMINMAX and Source/L4D2VR on the include path. Native PCVR-29 uses the PCVR-28 owner-tested interaction/render baseline plus neutral per-hand fit. The release qualification manifest states the exact shipped DLL hash and owner-test scope.
