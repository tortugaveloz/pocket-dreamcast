# Verilator builds of the GPU on its own with the Pocket's video-memory timing, for the new-GPU campaign (docs/gpu-new.md).
#   make frame RTL=ref   -> build_ref/Vframe_top   the reference: rtl/gpu (the v0.2 GPU)
#   make frame RTL=new   -> build_new/Vframe_top   rtl/gpun/*.sv replace the rtl/gpu/ modules of the same file name (a slice is a drop-in module; gpun may hold a whole GPU)
#   Vframe_top <prefix> +out=<vram dump> ...   (tb_gframe.cpp);   tools/gpun_cmp.sh compares the two on the captured pictures.
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
RTL ?= ref
G = ../../rtl/gpu
GN = ../../rtl/gpun
REFF = $(wildcard $(G)/*.sv)
GPUF = $(if $(filter new,$(RTL)),$(foreach f,$(REFF),$(if $(wildcard $(GN)/$(notdir $f)),$(GN)/$(notdir $f),$f)) $(filter-out $(addprefix $(GN)/,$(notdir $(REFF))),$(wildcard $(GN)/*.sv)),$(REFF))
# (packages first)
GPUS = $(filter %_pkg.sv,$(GPUF)) $(filter-out %_pkg.sv,$(GPUF))
FR = ../../rtl/soc/dc_vram_arb.sv ../../rtl/mem/dc_vmem.sv ../../rtl/mem/psram.sv ../mem/cram_model.sv frame_top.sv
FRAMEDEF ?= +define+TA_SPILL
FB = build_$(RTL)
frame: $(FB)/Vframe_top
$(FB)/Vframe_top: $(GPUS) $(FR) tb_gframe.cpp
	$(VERILATOR) --cc --exe --build -j 8 --timing -O2 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-MULTIDRIVEN -Wno-TIMESCALEMOD -Wno-lint -Wno-style -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC \
	    --x-assign fast --x-initial fast --public-flat-rw -CFLAGS -O2 --top-module frame_top $(FRAMEDEF) --Mdir $(FB) $(GPUS) $(FR) tb_gframe.cpp
clean:
	rm -rf build_ref build_new

# ---- the lock-step comparison of a new gpu_video (rtl/gpun/gpu_video.sv [+ its own files]) with the v0.2 one (renamed *_ref)
#   make vcmp [POL=0 FD=1024 URG=768 LONG=1 XSH=4];  build_vcmp_*/Vvcmp_top +seed=1 +n=200 [+slow=1]
POL ?= 0
FDV ?= 256
URGV ?= 64
LONGV ?= 0
XSHV ?= 0
VB = build_vcmp_p$(POL)_f$(FDV)_l$(LONGV)_x$(XSHV)
VREF = gpu_video gpu_spg gpu_fbread gpu_sdpram
VNEW = $(foreach m,gpu_video gpu_spg gpu_fbread,$(if $(wildcard $(GN)/$(m).sv),$(GN)/$(m).sv,$(G)/$(m).sv)) $(wildcard $(GN)/gv_*.sv)
vcmp: $(VB)/Vvcmp_top
$(VB)/Vvcmp_top: $(VNEW) $(G)/gpu_sdpram.sv vcmp_top.sv tb_vcmp.cpp
	mkdir -p $(VB)/ref; for m in $(VREF); do sed -E 's/\b($(subst $(eval) ,|,$(VREF)))\b/\1_ref/g' $(G)/$$m.sv > $(VB)/ref/$${m}_ref.sv; done
	$(VERILATOR) --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-MULTIDRIVEN -Wno-lint -Wno-style --x-assign fast --x-initial fast --top-module vcmp_top \
	    -GPOL=$(POL) -GFD=$(FDV) -GURG=$(URGV) -GLONG=$(LONGV) -GXSH=$(XSHV) --Mdir $(VB) $(VB)/ref/gpu_sdpram_ref.sv $(VB)/ref/gpu_spg_ref.sv $(VB)/ref/gpu_fbread_ref.sv $(VB)/ref/gpu_video_ref.sv \
	    $(G)/gpu_sdpram.sv $(VNEW) vcmp_top.sv tb_vcmp.cpp
