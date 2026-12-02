TARGET    := epochserver
BUILD     ?= debug
BUILD_DIR := build/$(BUILD)

CC  := gcc
SRC := $(wildcard *.c src/*.c)
OBJ := $(SRC:%.c=$(BUILD_DIR)/%.o)
DEP := $(OBJ:.o=.d)

# c17 + POSIX: strikt C, men med socket-API:t tillgängligt
# -Iinclude gör att headers kan inkluderas med bara filnamnet
CPPFLAGS := -D_POSIX_C_SOURCE=200809L -Iinclude -MMD -MP
CFLAGS   := -std=c17

WARNINGS := -Wall -Wextra -Werror -Wpedantic \
            -Wshadow -Wconversion -Wsign-conversion \
            -Wformat=2 -Wformat-overflow=2 -Wformat-truncation=2 \
            -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition \
            -Wcast-qual -Wpointer-arith -Wwrite-strings \
            -Wundef -Wvla -Wnull-dereference -Wdouble-promotion \
            -Wduplicated-cond -Wduplicated-branches -Wlogical-op
CFLAGS += $(WARNINGS)

LDLIBS += -lsodium

# Inställningar för sanitizers vid körning, används av make run
ASAN_ENV := ASAN_OPTIONS=detect_stack_use_after_return=1:strict_string_checks=1:detect_invalid_pointer_pairs=2
UBSAN_ENV := UBSAN_OPTIONS=print_stacktrace=1
TSAN_ENV := TSAN_OPTIONS=second_deadlock_stack=1

ifeq ($(BUILD),debug)
  # ASan inkluderar LeakSanitizer på Linux. Fortify stör ASan:s kontroller.
  SANITIZERS := -fsanitize=address,undefined,float-divide-by-zero,float-cast-overflow \
                -fsanitize=pointer-compare,pointer-subtract -fno-sanitize-recover=all
  CPPFLAGS += -U_FORTIFY_SOURCE
  CFLAGS   += -g3 -O1 -fno-omit-frame-pointer $(SANITIZERS)
  LDFLAGS  += $(SANITIZERS)
  RUN_ENV  := $(ASAN_ENV) $(UBSAN_ENV)
else ifeq ($(BUILD),tsan)
  # TSan går inte att kombinera med ASan, därför ett eget bygge
  SANITIZERS := -fsanitize=thread
  CPPFLAGS += -U_FORTIFY_SOURCE
  CFLAGS   += -g3 -O1 -fno-omit-frame-pointer $(SANITIZERS)
  LDFLAGS  += $(SANITIZERS)
  # setarch -R stänger av ASLR, annars kraschar gcc 13:s TSan vid start på nya kärnor
  RUN_ENV  := $(TSAN_ENV) setarch -R
else ifeq ($(BUILD),release)
  # Ubuntus gcc definierar redan _FORTIFY_SOURCE, därav -U först
  CPPFLAGS += -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=3
  CFLAGS   += -O2 -fPIE -fstack-protector-strong -fstack-clash-protection \
              -fcf-protection
  LDFLAGS  += -pie -Wl,-z,relro,-z,now,-z,noexecstack
else
  $(error BUILD måste vara debug, tsan eller release, inte '$(BUILD)')
endif

.PHONY: all release tsan run clean

all: $(BUILD_DIR)/$(TARGET)

release:
	$(MAKE) BUILD=release

tsan:
	$(MAKE) BUILD=tsan

run: all
	$(RUN_ENV) ./$(BUILD_DIR)/$(TARGET)

$(BUILD_DIR)/$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# $(@D) är katalogen för målfilen, t.ex. build/debug/src för src/*.c
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build

-include $(DEP)
