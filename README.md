# tinyhttp_server

TinyHTTPD2 is a small C HTTP server project. This repository contains server
scaffolding and supporting code for command-line options, logging, local-time
formatting, and memory-allocation statistics.

> **Status:** The project is under development. Check the current source and
> build rules before relying on runtime behavior or assuming the server is ready
> for production.

## Project layout

- `src/server.c`, `src/server.h` - server state and logging.
- `src/options.c`, `src/options.h` - command-line option parsing. The default
  port is `8086`; up to 16 bind addresses can be stored.
- `src/localtime.c` - local-time support used by logging.
- `src/zmalloc.c`, `src/zmalloc.h` - allocation helpers and memory statistics.
- `src/config.h` - compile-time hints and memory/threading constants.
- `src/Makefile` - compiler flags and build rules.

## `src/config.h`

- `likely(condition)` and `unlikely(condition)` provide branch-prediction hints
  on GCC-compatible compilers. On other compilers, they evaluate to the
  condition without a hint.
- `IO_THREADS_MAX_NUM` sets the configured I/O thread limit to `256`.
- `CACHE_LINE_SIZE` defaults to `128` bytes on Apple AArch64 and `64` bytes on
  other platforms. Define it before including `config.h` to override the
  default. The allocator helpers use it for cache-line alignment and padding.

These settings are compile-time defaults, not runtime options.

## Building

From the repository root, run:

```sh
make
```

The top-level Makefile delegates to `src/Makefile`. The source Makefile uses
`-O3` by default and enables link-time optimization with that setting. On Linux,
it selects jemalloc by default; `make USE_JEMALLOC=no` selects the system
allocator instead.

## Command-line options

The option parser accepts:

- `-p PORT` or `--port PORT` to set the port.
- `-H "ADDRESS ..."` or `--hosts "ADDRESS ..."` to provide bind addresses.

The default port is `8086`. See `src/options.c` for the current parser behavior.
