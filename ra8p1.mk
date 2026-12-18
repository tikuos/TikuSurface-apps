#
# Tiku Operating System v0.06
# Simple. Persistent. Intelligent.
# http://tiku-os.org
#
# Authors: Ambuj Varshney <ambuj@tiku-os.org>
#
# ra8p1.mk - EK-RA8P1 application packages
#
# Builds the four board packages with the exported SDK. When the firmware ELF
# is available, the SDK checks each module against it.
#
# SPDX-License-Identifier: Apache-2.0

# Include from the firmware build or run with make -f ra8p1.mk TSP_SDK=...
TSP_RULES := $(lastword $(MAKEFILE_LIST))
TSP_ROOT := $(dir $(TSP_RULES))
TSP_OUT ?= build/ra8p1
TSP_CROSS ?= arm-none-eabi-
TSP_PYTHON ?= python3
TSP_CLI := $(TSP_PYTHON) "$(TSP_OUT)/sdk/app_sdk.py"
TSP_ARM_APPS := calculator magnify vfs_explorer

.PHONY: ra8p1-packages ra8p1-swatches-package
ra8p1-packages: $(addprefix $(TSP_OUT)/,$(addsuffix .tsp,swatches $(TSP_ARM_APPS)))
ra8p1-swatches-package: $(TSP_OUT)/swatches.tsp

$(TSP_OUT)/sdk/.unpacked: $(TSP_SDK) $(TSP_RULES)
	@test -n "$(TSP_SDK)" || { echo "Set TSP_SDK to the EK-RA8P1 SDK archive"; exit 1; }
	@mkdir -p "$(@D)"
	unzip -qo "$(TSP_SDK)" -d "$(@D)"
	@touch "$@"

$(TSP_OUT)/swatches.tsp: $(TSP_ROOT)swatches/swatches.c $(TSP_ROOT)swatches/app.manifest \
        $(TSP_ROOT)swatches/palette.rgb
$(TSP_OUT)/swatches.tsp: private TSP_MANIFEST := $(TSP_ROOT)swatches/app.manifest
$(TSP_OUT)/swatches.tsp: private TSP_RESOURCES := --resource "$(TSP_ROOT)swatches/palette.rgb"
$(foreach app,$(TSP_ARM_APPS),$(eval $(TSP_OUT)/$(app).tsp: $(addprefix $(TSP_ROOT)$(app)/$(app).,c h manifest)))

$(TSP_OUT)/%.tsp: $(TSP_OUT)/sdk/.unpacked $(TSP_FIRMWARE)
	$(TSP_CLI) build --cross "$(TSP_CROSS)" $(if $(filter swatches,$*),,-D SURFACE_APP_MODULE=1) \
	    -o "$(TSP_OUT)/$*.so" "$(TSP_ROOT)$*/$*.c"
ifneq ($(strip $(TSP_FIRMWARE)),)
	$(TSP_CLI) check --firmware "$(TSP_FIRMWARE)" "$(TSP_OUT)/$*.so"
endif
	$(TSP_CLI) package "$(TSP_OUT)/$*.so" "$(or $(TSP_MANIFEST),$(TSP_ROOT)$*/$*.manifest)" \
	    $(TSP_RESOURCES) -o "$@"
