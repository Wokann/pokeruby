### Build Configuration ###

# Default variables
GAME_VERSION  ?= RUBY
GAME_REVISION ?= 0
# Accept the previous GAME_LANGUAGE option for existing build scripts.
ifdef GAME_LANGUAGE
  LANGUAGE := $(GAME_LANGUAGE)
endif
LANGUAGE      ?= ENGLISH
GAME_BOX      ?= 0
DEBUG         ?= 0
MODERN        ?= 0
DEBUG_FIX     ?= 0
COMPARE       ?= 0

# For gbafix
MAKER_CODE  := 01

# Version
ifeq ($(GAME_VERSION), RUBY)
  BUILD_NAME := ruby
  TITLE      := POKEMON RUBY
  GAME_CODE  := AXV
else
ifeq ($(GAME_VERSION), SAPPHIRE)
  BUILD_NAME := sapphire
  TITLE      := POKEMON SAPP
  GAME_CODE  := AXP
else
  $(error unknown version $(GAME_VERSION))
endif
endif

# Language
ifeq ($(LANGUAGE), ENGLISH)
  GAME_CODE := $(GAME_CODE)E
  BUILD_SUFFIX :=
else ifeq ($(LANGUAGE), FRENCH)
  GAME_CODE := $(GAME_CODE)F
  BUILD_SUFFIX := _fr
else ifeq ($(LANGUAGE), ITALIAN)
  GAME_CODE := $(GAME_CODE)I
  BUILD_SUFFIX := _it
else ifeq ($(LANGUAGE), SPANISH)
  GAME_CODE := $(GAME_CODE)S
  BUILD_SUFFIX := _es
else ifeq ($(LANGUAGE), GERMAN)
  GAME_CODE := $(GAME_CODE)D
  BUILD_SUFFIX := _de
else
  $(error unknown language $(LANGUAGE))
endif
BUILD_NAME := $(BUILD_NAME)$(BUILD_SUFFIX)

# Revision
ifeq ($(GAME_REVISION), 1)
  BUILD_NAME := $(BUILD_NAME)_rev1
else
ifeq ($(GAME_REVISION), 2)
  BUILD_NAME := $(BUILD_NAME)_rev2
else ifneq ($(GAME_REVISION), 0)
  $(error unknown revision $(GAME_REVISION))
endif
endif

# Only German Sapphire Rev0 has a distinct international Box image.
ifeq ($(GAME_BOX),1)
  ifneq ($(BUILD_NAME),sapphire_de)
    $(error use the matching retail target for this release)
  endif
  BUILD_NAME := $(BUILD_NAME)_box
else ifneq ($(GAME_BOX),0)
  $(error unknown GAME_BOX setting $(GAME_BOX))
endif

# Debug fixes (always nonmatching)
ifeq ($(DEBUG_FIX), 1)
  override DEBUG := 1
endif

# Debug
ifeq ($(DEBUG), 1)
  BUILD_NAME := $(BUILD_NAME)_debug
ifeq ($(DEBUG_FIX), 1)
  BUILD_NAME := $(BUILD_NAME)_fixed
endif
endif
