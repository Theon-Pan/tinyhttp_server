uname_S := $(shell sh -c 'uname -s 2> /dev/null || echo not')
uname_M := $(shell sh -c 'uname -m 2> /dev/null || echo not')
CLANG := $(findstring clang, $(shell sh -c '$(CC) --version | head -1'))


# Optimization flags.
OPTIMIZATION?=-O3
ifeq ($(OPTIMIZATION), -O3)
	# Set Link Time Optimization flag
	ifeq (clang, $(CLANG))
		OPTIMIZATION+=-flto
	else
		OPTIMIZATION+=-flto=auto -ffat-lto-objects
	endif
endif
DEPENDENCY_TARGETS=
NODEPS:=clean disclean

# Default settings
STD=-pedantic

# Use -Wno-c11-extensions on clang, either where explicitly used or on
# platforms we can assume it's being used.
ifeq (clang, $(CLANG))
	STD+=-Wno-c11-extensions
else
ifneq (, $(findstring, FreeBSD, $(uname_S)))
	# If run on FreeBSD platform
	STD+=-Wno-c11-extensions
endif
endif
WARN=-Wall -W -Wno-missing-field-initializers -Werror=deprecated-declarations -Wstrict-prototypes -Werror=undef
OPT=$(OPTIMIZATION)

# Detect if the compiler supports C11 _Atomic
# NUMBER_SIGN_CHAR is a workaround to support both GNU Make 4.3 and older versions.
NUMBER_SIGN_CHAR := \#
C11_ATOMIC := $(shell sh -c 'echo "$(NUMBER_SIGN_CHAR)include <stdatomic.h>" > foo.c; \
	$(CC) -std=gnu11 -c foo.c -o foo.o > /dev/null 2>&1; \
	if [ -f foo.o ]; then echo "yes"; rm foo.o; fi; rm foo.c')

ifeq ($(C11_ATOMIC), yes)
	STD+=-std=gnu11
else
	STD+=-std=c99
endif

# Set the installation configuration
PREFIX?=/usr/local
INSTALL_BIN=$(PREFIX)/bin
INSTALL_LIB=$(PREFIX)/lib
INSTALL=install
PKG_CONFIG?=pkg_config

ifndef PYTHON
PYTHON := $(shell which python3 || which python)
endif

# Default allocator defaults to jemalloc on Linux and libc otherwise
MALLOC=libc
ifeq ($(uname_S),Linux)
	MALLOC=jemalloc
endif

# Backwards compatibility for selecting an allocator
ifeq ($(USE_TCMALLOC),yes)
	MALLOC=tcmalloc
endif

ifeq ($(USE_TCMALLOC_MINIMAL),yes)
	MALLOC=tcmalloc_minimal
endif

ifeq ($(USE_JEMALLOC),yes)
	MALLOC=jemalloc
endif

ifeq ($(USE_JEMALLOC),no)
	MALLOC=libc
endif


FINAL_CFLAGS=$(STD) $(WARN) $(OPT)
FINAL_LDFLAGS=$(LDFLAGS) $(OPT) $(SERVER_LDFLAGS) $(DEBUG)
FINAL_LIBS=-lm
DEBUG=-g -ggdb

ifeq ($(MALLOC),tcmalloc)
	FINAL_CFLAGS+= -DUSE_TCMALLOC
	FINAL_LIBS+= -ltcmalloc
endif

ifeq ($(MALLOC),tcmalloc_minimal)
	FINAL_CFLAGS+= -DUSE_TCMALLOC
	FINAL_LIBS+= -ltcmalloc_minimal
endif

ifeq ($(MALLOC),jemalloc)
	DEPENDENCY_TARGETS+= jemalloc
	FINAL_CFLAGS+= -DUSE_JEMALLOC -I../deps/jemalloc/include
	FINAL_LIBS := ../deps/jemalloc/lib/libjemalloc.a $(FINAL_LIBS)
endif

# Define QUITE mode display style
CCCOLOR="\033[34m"
LINKCOLOR="\033[34;1m"
SRCCOLOR="\033[33m"
BINCOLOR="\033[37;1m"
MAKECOLOR="\033[32;1m"
ENDCOLOR="\033[0m"

ifndef V
QUIET_CC = @printf '	%b %b\n' $(CCCOLOR)CC$(ENDCOLOR) $(SRCCOLOR)$@$(ENDCOLOR) 1>&2;
QUIET_GEN = @printf '	%b %b\n' $(CCCOLOR)GEN$(ENDCOLOR) $(SRCCOLOR)$@$(ENDCOLOR) 1>&2;
QUIET_LINK = @printf '	%b %b\n' $(LINKCOLOR)LINK$(ENDCOLOR) $(BINCOLOR)$@$(ENDCOLOR) 1>&2;
QUIET_INSTALL = @printf '	%b %b\n' $(LINKCOLOR)INSTALL$(ENDCOLOR) $(BINCOLOR)$@$(ENDCOLOR) 1>&2;
QUIET_AR = @printf '	%b %b\n' $(CCCOLOR)ARCHIVE$(ENDCOLOR) $(BINCOLOR)$@$(ENDCOLOR) 1>&2;
endif

# Define compiling, linking command
SERVER_CC = $(QUIET_CC)$(CC) $(FINAL_CFLAGS) -I
SERVER_AR = $(QUIET_AR)$(AR)
SERVER_LD = $(QUIET_LINK)$(CC) $(FINAL_CFLAGS)
ENGINE_INSTALL = $(QUIET_INSTALL)$(INSTALL)

# Define the engine server name
ENGINE_NAME = tinyhttpd2
SERVER_NAME = $(ENGINE_NAME)$(PROG_SUFFIX)

# Append the object file name to the list
ENGINE_SERVER_OBJ = \
	localtime.o 	\
	options.o		\
	server.o		\
	serverassert.o	\
	sds.o			\
	zmalloc.o		\
	util.o			\

ALL_SOURCES = $(sort $(patsubst %.o, %.c, $(ENGINE_SERVER_OBJ)))

ALL_BUILD_PREREQUISITES = $(SERVER_NAME)

all: $(ALL_BUILD_PREREQUISITES)
	@echo ""
	@echo "Hint: It's a good idea to run 'make test' ;)"
	@echo ""

.PHONY: all

clean:
	rm -rf $(SERVER_NAME)

.PHONY: clean

distclean: clean
	-(rm -rf .make-*)

.PHONY: distclean

persist-settings: distclean
	echo STD=$(STD) >> .make-settings
	echo WARN=$(WARN) >> .make-settings
	echo OPT=$(OPT) >> .make-settings
	echo PROG_SUFFIX=$(PROG_SUFFIX) >> .make-settings
	echo PREV_FINAL_CFLAGS=$(FINAL_CFLAGS) >> .make-settings
	echo PREV_FINAL_LDFLAGS=$(FINAL_LDFLAGS) >> .make-settings

.PHONY: persist-settings

# Prerequisites target
.make-prerequisites:
	@touch $@

# Clean everything, persist settings and build dependencies if anything changed
ifneq ($(strip $(PREV_FINAL_CFLAGS)), $(strip $(FINAL_CFLAGS)))
.make-prerequisites: persist-settings
endif

ifneq ($(strip $(PREV_FINAL_LDFLAGS)), $(strip $(FINAL_LDFLAGS)))
.make-prerequisites: persist-settings
endif

# Generating Makefile.dep to enable automatic rebuild tracking when header files change.
Makefile.dep:
	-$(SERVER_CC) -MM $(ALL_SOURCES) > Makefile.dep 2>/dev/null || true

# Make sure only include Makefile.dep when the make command is not in NODEPS list.
ifeq (0, $word($(findstring $(MAKECMDGOALS), $(NODEPS))))
-include Makefile.dep
endif

%.o: %.c .make-prerequisites
	$(SERVER_CC) -MMD -o $@ -c $<

# tinyhttpd2
$(SERVER_NAME): $(ENGINE_SERVER_OBJ)
	$(SERVER_LD) -o $@ $^ $(FINAL_LIBS)