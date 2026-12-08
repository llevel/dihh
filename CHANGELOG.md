# Changelog

## 1.1.9 — 2026-12-08

### Added

- `syn.request` and `syn.http_request`, wired to the executor's real HTTP `request` implementation.
- `syn.protect_gui` / `syn.unprotect_gui` — reparent a GUI into `gethui()` and back to `PlayerGui`.
- `syn.set_thread_identity` / `syn.get_thread_identity` — real identity get/set, not shims.
- `syn.queue_on_teleport` — real queue-on-teleport alias.

### Changed

- `syn.websocket` unchanged; the table is now created when missing instead of being rebuilt.
- Version bump to 1.1.9 (`Orion.vcxproj`, `module_info.hpp`).

## 1.1.8 — 2026-12-08

### Fixed

- `require()` on game ModuleScripts: per-VM wrapper captures the original function, opens the ScriptContext bypass only for the duration of the call and clears it 1 ms later. At rest `ScriptContext+0xA30` is `off`, so `detect_logger` no longer reports `ReqBypass: dtc`. `__orion_require_bypass` is the explicit entry point.
- `getsenv`, `gettenv`, `getscriptthread`: only accept live threads, so stale proto/thread pointers no longer corrupt the lookup.

## 1.1.7 — 2026-12-08

### Fixed

- Luau integrity: preserve registry tag bits when writing strings and initialise `TString::lowBits`, so the violation word stays `0x7` instead of decaying to `0x3` / `0x4` as scripts allocate strings.

### Verified

- debUNC v2.14.0, 213 tests: 210 passed, 0 failed, 3 skipped, 0 missing (100%).
- `ALuauReader.exe`: `violations: 0x7 (clean) g=0x7 a=0x7`.
- `detect_logger.exe`: `clean`, `ReqBypass: off`, `require bypass=1` count 0.
- Luraph v15.2 sample (287,279 B): compiles and runs; Luarmor V4 bootstrapper completes its auth HTTP and prints its bootstrap line.
