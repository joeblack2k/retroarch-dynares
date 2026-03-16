# RGB-Pi Build and Release Notes

## Context

This source tree was used to produce a working RGB-Pi-facing RetroArch bundle
that was later packaged into the public updater repository:

- [kodi-rgbpi](https://github.com/joeblack2k/kodi-rgbpi)

That updater repository publishes the tested binary artifacts:
- `retroarch-rgbpi.tar.gz`
- `cores.tar.gz`
- `timings.dat`
- `kodi.deb`
- `manifest.json`

This repository is the source-side handoff for the RetroArch portion.

## Working target environment

Known-good RGB-Pi runtime target:
- Raspberry Pi 4
- Kernel `5.15.45-v8+`
- 15 kHz CRT TV output path
- RGB-Pi UI / launcher stack

Known runtime paths on the working target:
- RetroArch binary: `/opt/retroarch/retroarch`
- Cores: `/opt/retroarch/cores`
- RGB-Pi data: `/opt/rgbpi/ui/data`
- `timings.dat`: `/opt/rgbpi/ui/data/timings.dat`

## Why this was needed

The original RGB-Pi project shipped:
- a custom RetroArch binary
- launcher-facing DynaRes behavior
- proprietary UI/runtime pieces

But did not publish the full matching source for the modified RetroArch path.

This source repository captures the reconstructed compatibility work that was
necessary to keep newer RetroArch builds usable with an RGB-Pi-style launcher.

## Building

The exact build command depends on the Pi environment, but the important rule is
to build against the same broad stack that is known to work for CRT output.

The practical lesson from the project was:
- the kernel + KMS/DRM + Mesa/GLES route matters
- upgrading userspace alone is not enough

If you are reproducing the working behavior, prefer building on or for a Pi 4
environment that matches the working RGB-Pi image closely.

## Publishing workflow

Source repo:
- this repository

Binary release repo:
- `kodi-rgbpi`

Recommended workflow:

1. change and validate source here
2. build/test on the RGB-Pi target
3. package the tested binary as `retroarch-rgbpi.tar.gz`
4. update `kodi-rgbpi/manifest.json`
5. publish release assets in `kodi-rgbpi`

## What still needs future work

- richer use of `dynares_crt_type`
- more faithful implementation of vendor DynaRes heuristics
- explicit live switching behavior for cores that change geometry often
- better documentation of launcher-side config generation
- optional path that reintroduces Switchres in a controlled, compatible way
