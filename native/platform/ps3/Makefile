# PS3 renderer object build (requires an installed PSL1GHT + rsxkit checkout).
# Usage:
#   make -C native/platform/ps3 PSL1GHT=/path/to/psl1ght RSXKIT=/path/to/rsxkit
# Produces backend + portable SRM1/mesh objects; this is not a complete game ELF/PKG.

ifeq ($(strip $(PSL1GHT)),)
$(error PSL1GHT is required; point it at the PSL1GHT installation)
endif
ifeq ($(strip $(RSXKIT)),)
$(error RSXKIT is required; point it at the rsxkit v0.1 checkout)
endif

ROOT := ../../..
OUT := build
CC := ppu-gcc
CFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror -mcpu=cell -mhard-float -fmodulo-sched \
          -I$(PSL1GHT)/ppu/include -I$(RSXKIT)/include -I$(ROOT)/native/platform/ps3
.PHONY: all clean
all: $(OUT)/rsxkit_mesh_backend.o $(OUT)/mesh_renderer.o $(OUT)/srm1_loader.o $(OUT)/material.o
$(OUT):
	@mkdir -p $(OUT)
$(OUT)/rsxkit_mesh_backend.o: rsxkit_mesh_backend.c rsxkit_mesh_backend.h | $(OUT)
	$(CC) $(CFLAGS) -c rsxkit_mesh_backend.c -o $@
$(OUT)/mesh_renderer.o: $(ROOT)/native/render/mesh_renderer.c | $(OUT)
	$(CC) $(CFLAGS) -I$(ROOT)/native/render -I$(ROOT)/native/assets -c $< -o $@
$(OUT)/srm1_loader.o: $(ROOT)/native/assets/srm1_loader.c | $(OUT)
	$(CC) $(CFLAGS) -I$(ROOT)/native/assets -c $< -o $@
$(OUT)/material.o: $(ROOT)/native/render/material.c | $(OUT)
	$(CC) $(CFLAGS) -I$(ROOT)/native/render -c $< -o $@
clean:
	rm -rf $(OUT)
