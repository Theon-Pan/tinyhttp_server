# tinyhttp_server

TinyHTTPD2 is an in-development C HTTP server project. The current version
contains server scaffolding, command-line option parsing, structured and legacy
logging, local-time formatting, and allocation helpers with memory statistics.

> **Status:** The project is under development. Check the current source and
> build rules before relying on runtime behavior. The HTTP listening loop and
> full configuration-file loading are not implemented yet.

## Project layout

- `src/server.c`, `src/server.h` - server state, startup scaffolding, and logging.
- `src/options.c`, `src/options.h` - command-line option parsing. The default
  port is `8086`; up to 16 bind addresses can be stored.
- `src/localtime.c` - fork-safe local-time support used by logging.
- `src/zmalloc.c`, `src/zmalloc.h` - allocation helpers and memory statistics.
- `src/config.h` - compile-time hints and memory/threading constants.
- `src/Makefile` - compiler flags and build rules.
- `tinyhttpd2.conf` - example configuration text.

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

The top-level Makefile delegates to `src/Makefile`, which produces
`src/tinyhttpd2`. The source Makefile uses `-O3` and link-time optimization by
default.

The allocator is selected for the target platform:

- Linux uses jemalloc by default.
- macOS and other platforms use the system allocator by default.
- `make USE_JEMALLOC=no` explicitly uses the system allocator.
- `make USE_JEMALLOC=yes` explicitly uses jemalloc.
- `make USE_TCMALLOC=yes` or `make USE_TCMALLOC_MINIMAL=yes` selects tcmalloc.

Use `make clean` to remove the server binary.

## Command-line options

The option parser accepts:

- `-p PORT` or `--port PORT` to set the port. The value must be between `1`
  and `65535`.
- `-b ADDRESS ...` or `--bind ADDRESS ...` to provide one or more bind
  addresses. Up to 16 addresses are accepted.

Examples:

```sh
cd src
./tinyhttpd2 --port 8000
./tinyhttpd2 --bind 127.0.0.1
```

The default port is `8086`. See `src/options.c` for the current parser behavior.
Passing `-h`/`--help` or `-v`/`--version` is currently not implemented as a
long-option mode; these requests fall through to the parser's usage/error path.

## Configuration file

The executable may receive a configuration file path as its first argument:

```sh
cd src
./tinyhttpd2 ../tinyhttpd2.conf
```

The example file currently demonstrates the intended `bind` and `port`
directives:

```text
bind 127.0.0.1 -::1
port 8001
```

The current startup code recognizes the first argument as a config-file path,
but it does not yet load or apply directives from that file. Command-line
options are printed as normalized `bind` and `port` lines.
