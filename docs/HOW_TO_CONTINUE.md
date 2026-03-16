# How To Continue This Project

## Short version

This repository is the source-side base for continuing RGB-Pi DynaRes work on a
newer RetroArch codebase.

If you want to continue the project, start here:

1. read `docs/RGBPI_DYNARES.md`
2. inspect `gfx/video_dynares_compat.c`
3. verify how your launcher writes `dynares_*` keys
4. test on real CRT hardware, not just a flat panel

## Immediate high-value next steps

### 1. Make `dynares_crt_type` do real work

Right now it is mostly preserved as metadata and a compatibility field.

This is the best place to add:
- per-CRT policy
- per-output timing heuristics
- interlace/progressive preferences

### 2. Implement the missing booleans more deeply

The current source preserves:
- `dynares_flicker_reduction`
- `dynares_fast_mode`

But those fields are not yet translated into a full runtime policy layer.

### 3. Validate geometry changes on real content transitions

Especially important cases:
- PlayStation games that switch between gameplay and menus
- arcade titles with unusual refresh or framebuffer sizes
- handheld content that expands into a 240-line path

### 4. Decide whether Switchres should stay disabled

The current approach disables Switchres while DynaRes compatibility is active.

That makes behavior deterministic, but it is not necessarily the final design.
Future maintainers may want:
- a hybrid mode
- a launcher migration path
- a controlled fallback to Switchres for specific CRT types

## Companion repository

The binary/update delivery repository is:
- [joeblack2k/kodi-rgbpi](https://github.com/joeblack2k/kodi-rgbpi)

That repository is where tested runtime artifacts are currently published:
- `retroarch-rgbpi.tar.gz`
- `cores.tar.gz`
- `timings.dat`
- `kodi.deb`
- `manifest.json`

## Provenance note

This project was created because the original RGB-Pi binary modifications were
not fully source-available.

This repository should therefore be treated as:
- a documented compatibility reconstruction
- a base for further open development

not as an official vendor mirror.
