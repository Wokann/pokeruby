TOOLCHAIN := $(DEVKITARM)
COMPARE ?= 0

ifeq (compare,$(MAKECMDGOALS))
  COMPARE := 1
endif

# Default make rule
all: rom

# don't use dkP's base_tools anymore
# because the redefinition of $(CC) conflicts
# with when we want to use $(CC) to preprocess files
# thus, manually create the variables for the bin
# files, or use arm-none-eabi binaries on the system
# if dkP is not installed on this system

ifneq (,$(TOOLCHAIN))
ifneq ($(wildcard $(TOOLCHAIN)/bin),)
export PATH := $(TOOLCHAIN)/bin:$(PATH)
endif
endif

PREFIX := arm-none-eabi-
OBJCOPY := $(PREFIX)objcopy
AS := $(PREFIX)as

LD := $(PREFIX)ld
NM := $(PREFIX)nm
OBJDUMP := $(PREFIX)objdump

# note: the makefile must be set up so MODERNCC is never called
# if MODERN=0
MODERNCC := $(PREFIX)gcc

include config.mk

ifeq ($(OS),Windows_NT)
EXE := .exe
else
EXE :=
endif

ifeq (modern,$(MAKECMDGOALS))
  MODERN := 1
endif

# use arm-none-eabi-cpp for macOS
# as macOS's default compiler is clang
# and clang's preprocessor will warn on \u
# when preprocessing asm files, expecting a unicode literal
# we can't unconditionally use arm-none-eabi-cpp
# as installations which install binutils-arm-none-eabi
# don't come with it
ifneq ($(MODERN),1)
  ifeq ($(shell uname -s),Darwin)
    CPP := $(PREFIX)cpp
  else
    CPP := $(CC) -E
  endif
else
  CPP := $(PREFIX)cpp
endif
#### Tools ####

SHELL     := /bin/bash -o pipefail
ifeq ($(MODERN),0)
CC1       := tools/agbcc/bin/agbcc$(EXE)
else
CC1        = $(shell $(MODERNCC) --print-prog-name=cc1) -quiet
endif
CPP       := $(PREFIX)cpp
LD        := $(PREFIX)ld
OBJCOPY   := $(PREFIX)objcopy

# Variable filled out in other make files
AUTO_GEN_TARGETS :=
include make_tools.mk

# Tool executables
GFX       := $(TOOLS_DIR)/gbagfx/gbagfx$(EXE)
RSFONT    := $(TOOLS_DIR)/rsfont/rsfont$(EXE)
WAV2AGB   := $(TOOLS_DIR)/wav2agb/wav2agb$(EXE)
MID       := $(TOOLS_DIR)/mid2agb/mid2agb$(EXE)
SCANINC   := $(TOOLS_DIR)/scaninc/scaninc$(EXE)
PREPROC   := $(TOOLS_DIR)/preproc/preproc$(EXE)
RAMSCRGEN := $(TOOLS_DIR)/ramscrgen/ramscrgen$(EXE)
FIX       := $(TOOLS_DIR)/gbafix/gbafix$(EXE)
MAPJSON   := $(TOOLS_DIR)/mapjson/mapjson$(EXE)
JSONPROC  := $(TOOLS_DIR)/jsonproc/jsonproc$(EXE)

PERL := perl
SHA1 := $(shell { command -v sha1sum || command -v shasum; } 2>/dev/null) -c

ASFLAGS  := -mcpu=arm7tdmi -I include --defsym $(GAME_VERSION)=1 --defsym REVISION=$(GAME_REVISION) --defsym DEBUG_FIX=$(DEBUG_FIX) --defsym $(GAME_LANGUAGE)=1 --defsym DEBUG=$(DEBUG) --defsym MODERN=$(MODERN)
CPPFLAGS := -iquote include -Werror -Wno-trigraphs -D $(GAME_VERSION) -D REVISION=$(GAME_REVISION) -D $(GAME_LANGUAGE) -D=DEBUG_FIX$(DEBUG_FIX) -D STORAGE_DEBUG_FIX=$(DEBUG_FIX) -D DEBUG=$(DEBUG) -D MODERN=$(MODERN)
ifeq ($(MODERN),0)
CPPFLAGS += -I tools/agbcc/include -nostdinc -undef
CC1FLAGS := -g -mthumb-interwork -Wimplicit -Wparentheses -Wunused -Werror -O2 -fhex-asm
else
CC1FLAGS := -g -mthumb -mthumb-interwork -mabi=apcs-gnu -mcpu=arm7tdmi -O2 -fno-toplevel-reorder -fno-aggressive-loop-optimizations -Wno-pointer-to-int-cast -Wno-stringop-overflow
endif

ifneq (,$(NONMATCHING))
CPPFLAGS += -DNONMATCHING
ASFLAGS  += --defsym NONMATCHING=1
endif

#### Files ####

ROM := poke$(BUILD_NAME).gba
MAP := $(ROM:%.gba=%.map)
ELF := $(ROM:%.gba=%.elf)
SYM := $(ROM:%.gba=%.sym)

BUILD_DIR := build/$(BUILD_NAME)
ASSETS_DIR_NAME := $(BUILD_DIR)/assets
DATA_ASM_SUBDIR = data
MID_SUBDIR := sound/songs/midi
MID_BUILDDIR := $(BUILD_DIR)/$(MID_SUBDIR)

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

C_SOURCES    := $(wildcard src/*.c src/*/*.c src/*/*/*.c)
ASM_SOURCES  := $(wildcard src/*.s src/*/*.s asm/*.s data/*.s sound/*/*.s)

C_OBJECTS    := $(addprefix $(BUILD_DIR)/, $(C_SOURCES:%.c=%.o))
ASM_OBJECTS  := $(addprefix $(BUILD_DIR)/, $(ASM_SOURCES:%.s=%.o))
ALL_OBJECTS  := $(C_OBJECTS) $(ASM_OBJECTS) $(MID_OBJS)

OBJS_REL     := $(ALL_OBJECTS:$(BUILD_DIR)/%=%)

SUBDIRS        := $(sort $(dir $(ALL_OBJECTS)))
DATA_SRC_SUBDIR = src/data

GCC_VER = $(shell $(MODERNCC) -dumpversion)

ifeq ($(MODERN),0)
LIBDIRS := ../../tools/agbcc/lib
else
LIBDIRS := -L $(shell dirname $(shell $(MODERNCC) --print-file-name=libgcc.a)) -L $(shell dirname $(shell $(MODERNCC) --print-file-name=libc.a))
endif
LDFLAGS := $(LIBDIRS:%=-L %) -lgcc -lc -L../../libagbsyscall -lagbsyscall

ifeq ($(MODERN),0)
LD_SCRIPT := ld_script.ld
LD_SCRIPT_DEPS := $(BUILD_DIR)/sym_bss.ld $(BUILD_DIR)/sym_common.ld $(BUILD_DIR)/sym_ewram.ld $(BUILD_DIR)/memory.ld
else
LD_SCRIPT := ld_script_modern.ld
LD_SCRIPT_DEPS := $(BUILD_DIR)/sym_ewram.ld $(BUILD_DIR)/memory.ld
endif

# Special configurations required for lib files
ifeq ($(MODERN),0)
%src/siirtc.o:            CC1FLAGS := -mthumb-interwork
%src/agb_flash.o:         CC1FLAGS := -O1 -mthumb-interwork
%src/agb_flash_1m.o:      CC1FLAGS := -O1 -mthumb-interwork
%src/agb_flash_mx.o:      CC1FLAGS := -O1 -mthumb-interwork
%src/m4a.o:               CC1 := tools/agbcc/bin/old_agbcc$(EXE)
%src/libisagbprn.o:       CC1 := tools/agbcc/bin/old_agbcc$(EXE)
%src/libisagbprn.o:       CC1FLAGS := -mthumb-interwork
endif


#### Main Rules ####

ALL_BUILDS := ruby ruby_debug ruby_rev1 ruby_rev2 sapphire sapphire_debug sapphire_rev1 sapphire_rev2 ruby_de ruby_de_debug ruby_de_rev1 sapphire_de sapphire_de_debug sapphire_de_rev1
MODERN_BUILDS := $(ALL_BUILDS:%=%_modern)

# Available targets
.PHONY: all rom compare compare_all clean tidy syms libagbsyscall $(ALL_BUILDS)
.PHONY: $(ALL_BUILDS:%=compare_%)

# Wrapper targets delegate setup and dependency scanning to the selected build.
BUILD_WRAPPERS := compare_all $(ALL_BUILDS) $(MODERN_BUILDS) $(ALL_BUILDS:%=compare_%)
RULES_NO_SCAN += clean clean-assets tidy tidymodern tidynonmodern generated clean-generated
RULES_NO_SCAN += libagbsyscall $(BUILD_WRAPPERS)
.PHONY: clean-assets tidymodern tidynonmodern generated clean-generated

# Shared assets must have one writer. Each recursive build still uses -j.
ifneq (,$(filter $(BUILD_WRAPPERS),$(MAKECMDGOALS)))
.NOTPARALLEL:
endif

NODEP ?= 0
SETUP_PREREQS ?= 1
ifneq (,$(MAKECMDGOALS))
  ifeq (,$(filter-out $(RULES_NO_SCAN),$(MAKECMDGOALS)))
    NODEP := 1
    SETUP_PREREQS := 0
  endif
endif

.SHELLSTATUS ?= 0
ifeq ($(SETUP_PREREQS),1)
  $(foreach line, $(shell $(MAKE) -f make_tools.mk | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Failed to build tools)
  endif
  $(foreach line, $(shell $(MAKE) generated | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Failed to generate source files)
  endif
endif

MAKEFLAGS += --no-print-directory
# Clear the default suffixes
.SUFFIXES:
# Don't delete intermediate files
.SECONDARY:
# Delete files that weren't built properly
.DELETE_ON_ERROR:

# Create build subdirectories
$(shell mkdir -p $(SUBDIRS))

# Pretend rules that are actually flags defer to `make all`
modern: all
compare: all

# Build configurations in sequence because they share generated inputs.
compare_all:
	@set -e; for target in $(ALL_BUILDS); do \
		$(MAKE) compare_$$target; \
	done

# Other rules
rom: $(ROM)
ifeq ($(COMPARE),1)
	@$(SHA1) $(BUILD_NAME).sha1
endif

syms: $(SYM)

clean: tidy clean-tools clean-generated clean-assets
	@$(MAKE) clean -C libagbsyscall

clean-assets:
	$(RM) -r $(ASSETS_DIR_NAME)
	$(RM) $(MID_SUBDIR)/*.s
	$(RM) graphics/unused/redyellowgreen_frame.bin
	$(RM) $(DATA_ASM_SUBDIR)/layouts/layouts.inc $(DATA_ASM_SUBDIR)/layouts/layouts_table.inc
	$(RM) $(DATA_ASM_SUBDIR)/maps/connections.inc $(DATA_ASM_SUBDIR)/maps/events.inc $(DATA_ASM_SUBDIR)/maps/groups.inc $(DATA_ASM_SUBDIR)/maps/headers.inc
	find sound/direct_sound_samples -iname '*.bin' -exec rm {} +
	find graphics \( -iname '*.1bpp' -o -iname '*.4bpp' -o -iname '*.8bpp' -o -iname '*.gbapal' -o -iname '*.lz' -o -iname '*.rl' \) -exec rm {} +
	find $(DATA_ASM_SUBDIR)/maps \( -iname 'connections.inc' -o -iname 'events.inc' -o -iname 'header.inc' \) -exec rm {} +

tidy: tidynonmodern tidymodern

# Include the selected configuration even for nonmatching DEBUG_FIX builds.
CLEAN_BUILDS := $(sort $(ALL_BUILDS) $(patsubst %_modern,%,$(BUILD_NAME)))
ALL_BUILDS_DIRS := $(CLEAN_BUILDS:%=build/%)
MODERN_BUILDS_DIRS := $(CLEAN_BUILDS:%=build/%_modern)

tidynonmodern:
	$(RM) $(CLEAN_BUILDS:%=poke%{.gba,.elf,.map})
	$(RM) -r $(ALL_BUILDS_DIRS)

tidymodern:
	$(RM) $(CLEAN_BUILDS:%=poke%_modern{.gba,.elf,.map})
	$(RM) -r $(MODERN_BUILDS_DIRS)

$(ROM): %.gba: %.elf
	$(OBJCOPY) -O binary --gap-fill 0xFF --pad-to 0x9000000 $< $@
	$(FIX) $@ -p --silent

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=$(MODERN)

%.elf: $(LD_SCRIPT) $(LD_SCRIPT_DEPS) $(ALL_OBJECTS) libagbsyscall
	@echo "cd $(BUILD_DIR) && $(LD) -T ../../$(LD_SCRIPT) --print-memory-usage -Map ../../$(MAP) -o ../../$@ <objects> <lib>"
	@cd $(BUILD_DIR) && $(LD) -T ../../$(LD_SCRIPT) --print-memory-usage -Map ../../$(MAP) -o ../../$@ $(OBJS_REL) $(LDFLAGS)
	$(FIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(GAME_REVISION) --silent

$(BUILD_DIR)/memory.ld: memory.txt tools/cpp-toplevel-only.awk
	$(CPP) $(CPPFLAGS) -C -MMD -MP -MQ $@ -MF $(BUILD_DIR)/memory.d -x c-header $< | awk -f tools/cpp-toplevel-only.awk > $@

ifneq ($(NODEP),1)
-include $(BUILD_DIR)/memory.d
endif

$(BUILD_DIR)/sym_bss.ld: sym_bss.txt $(RAMSCRGEN)
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.ld=.txt)
	$(RAMSCRGEN) .bss $(@:.ld=.txt) $(GAME_LANGUAGE) > $@

$(BUILD_DIR)/sym_ewram.ld: sym_ewram.txt $(RAMSCRGEN)
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.ld=.txt)
	$(RAMSCRGEN) ewram_data $(@:.ld=.txt) $(GAME_LANGUAGE) > $@

$(BUILD_DIR)/sym_common.ld: sym_common.txt $(C_OBJECTS) $(RAMSCRGEN)
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.ld=.txt)
	$(RAMSCRGEN) COMMON $(@:.ld=.txt) $(GAME_LANGUAGE) -c $(BUILD_DIR)/src,common_syms > $@

$(C_OBJECTS): $(BUILD_DIR)/%.o: %.c
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< -o $(BUILD_DIR)/$*.i
	@$(PREPROC) -g $(ASSETS_DIR_NAME) $(BUILD_DIR)/$*.i charmap.txt | $(CC1) $(CC1FLAGS) -o $(BUILD_DIR)/$*.s
	@printf ".text\n\t.align\t2, 0\n" >> $(BUILD_DIR)/$*.s
	@$(AS) $(ASFLAGS) -W -o $@ $(BUILD_DIR)/$*.s

$(BUILD_DIR)/%.d: %.c $(SCANINC)
	@$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) -I include -I tools/agbcc/include $<

$(BUILD_DIR)/%.d: %.s $(SCANINC)
	@$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) -I include -I "" $<

ifneq ($(NODEP),1)
include $(C_OBJECTS:.o=.d)
include $(ASM_OBJECTS:.o=.d)
endif

# Only .s files in data need preproc
$(BUILD_DIR)/data/%.o: data/%.s
	@echo "$(AS) <flags> -o $@ $<"
	@$(PREPROC) $< charmap.txt | $(CPP) -I include | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(BUILD_DIR)/%.o: %.s
	@echo "$(AS) <flags> -o $@ $<"
	@$(AS) $(ASFLAGS) $< -o $@

# "friendly" target names for convenience sake
ruby:              ; @$(MAKE) GAME_VERSION=RUBY
ruby_debug:        ; @$(MAKE) GAME_VERSION=RUBY DEBUG=1
ruby_rev1:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1
ruby_rev2:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=2
sapphire:          ; @$(MAKE) GAME_VERSION=SAPPHIRE
sapphire_debug:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1
sapphire_rev1:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1
sapphire_rev2:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2
ruby_de:           ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN
ruby_de_debug:     ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN DEBUG=1
ruby_de_rev1:      ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN GAME_REVISION=1
sapphire_de:       ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN
sapphire_de_debug: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN DEBUG=1
sapphire_de_rev1:  ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN GAME_REVISION=1

modern:                   ; @$(MAKE) GAME_VERSION=RUBY MODERN=1
ruby_modern:              ; @$(MAKE) GAME_VERSION=RUBY MODERN=1
ruby_debug_modern:        ; @$(MAKE) GAME_VERSION=RUBY DEBUG=1 MODERN=1
ruby_rev1_modern:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1 MODERN=1
ruby_rev2_modern:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=2 MODERN=1
sapphire_modern:          ; @$(MAKE) GAME_VERSION=SAPPHIRE MODERN=1
sapphire_debug_modern:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1 MODERN=1
sapphire_rev1_modern:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1 MODERN=1
sapphire_rev2_modern:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2 MODERN=1
ruby_de_modern:           ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN MODERN=1
ruby_de_debug_modern:     ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN DEBUG=1 MODERN=1
ruby_de_rev1_modern:      ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN GAME_REVISION=1 MODERN=1
sapphire_de_modern:       ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN MODERN=1
sapphire_de_debug_modern: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN DEBUG=1 MODERN=1
sapphire_de_rev1_modern:  ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN GAME_REVISION=1 MODERN=1

compare_ruby:              ; @$(MAKE) GAME_VERSION=RUBY COMPARE=1
compare_ruby_debug:        ; @$(MAKE) GAME_VERSION=RUBY DEBUG=1 COMPARE=1
compare_ruby_rev1:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1 COMPARE=1
compare_ruby_rev2:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=2 COMPARE=1
compare_sapphire:          ; @$(MAKE) GAME_VERSION=SAPPHIRE COMPARE=1
compare_sapphire_debug:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1 COMPARE=1
compare_sapphire_rev1:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1 COMPARE=1
compare_sapphire_rev2:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2 COMPARE=1
compare_ruby_de:           ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN COMPARE=1
compare_ruby_de_debug:     ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN DEBUG=1 COMPARE=1
compare_ruby_de_rev1:      ; @$(MAKE) GAME_VERSION=RUBY GAME_LANGUAGE=GERMAN GAME_REVISION=1 COMPARE=1
compare_sapphire_de:       ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN COMPARE=1
compare_sapphire_de_debug: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN DEBUG=1 COMPARE=1
compare_sapphire_de_rev1:  ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_LANGUAGE=GERMAN GAME_REVISION=1 COMPARE=1


GFX_OPTS :=

include graphics_file_rules.mk
include map_data_rules.mk
include json_data_rules.mk
include audio_rules.mk

# Both C and data assembly pass through preproc, including the map rules.
$(C_OBJECTS) $(filter $(BUILD_DIR)/data/%.o,$(ASM_OBJECTS)): charmap.txt $(PREPROC)

# Standalone generation needs the same two host tools as normal setup.
$(MAPJSON): $(TOOLS_DIR)/mapjson ;
$(JSONPROC): $(TOOLS_DIR)/jsonproc ;

generated: $(AUTO_GEN_TARGETS)

clean-generated:
	$(RM) $(AUTO_GEN_TARGETS)

%.1bpp:   %.png $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.4bpp:   %.png $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.8bpp:   %.png $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.gbapal: %.pal $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.gbapal: %.png $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.lz:     % $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)
%.rl:     % $(GFX) ; $(GFX) $< $@ $(GFX_OPTS)

###################
### Symbol file ###
###################

$(SYM): $(ELF)
	$(OBJDUMP) -t $< | sort -u | grep -E "^0[2389]" | $(PERL) -p -e 's/^(\w{8}) (\w).{6} \S+\t(\w{8}) (\S+)$$/\1 \2 \3 \4/g' > $@
