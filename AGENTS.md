# Flower Child Filter

Architect is Argi. This repository is flower-child-filter-clap.

## Build permission

Plugin builds require Architect's explicit permission. Do not infer build
approval from requests to edit, fix, port, inspect, or rename source.
Do not configure/compile plugin targets, generate new plugin binaries, build
renderer proof executables, dispatch build workflows, or publish replacement
binaries without explicit permission for those actions.
Source edits and static checks such as git diff --check are allowed.
Build/publish workflows are manual-only and intentionally disabled remotely.
Do not re-enable them or invoke them without Architect's permission.

## Scope

Keep the waveform renderer minimal: 1D time/amplitude woscope beam, with the
original Flower Child filtered zero-crossing locking. Do not import the
Prettyscope feature set or introduce a shared renderer framework.
Preserve original third-party sources and license notices in reference/.
Report unvalidated source changes separately from previously tested builds.
