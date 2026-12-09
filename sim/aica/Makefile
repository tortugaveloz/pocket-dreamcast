# Verilator builds of the sound block's testbenches.
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2

ARM = ../../rtl/aica/aica_sdpram.sv ../../rtl/aica/arm7_core.sv
arm: build_arm/Varm7_core
build_arm/Varm7_core: $(ARM) tb_arm.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module arm7_core --Mdir build_arm $(ARM) tb_arm.cpp
# the instruction decoder alone (tools/arm_check_decode.py)
armdec: build_armdec/Varm7_dec
build_armdec/Varm7_dec: $(ARM) tb_armdec.cpp
	$(VERILATOR) $(VFLAGS) --top-module arm7_dec --Mdir build_armdec $(ARM) tb_armdec.cpp
# the 64 channels against the model (aica_model.h)
CHAN = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_chan.sv
chan: build_chan/Vaica_chan
build_chan/Vaica_chan: $(CHAN) tb_chan.cpp aica_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module aica_chan --Mdir build_chan $(CHAN) tb_chan.cpp
# the channels as the Pocket builds them: no low-pass filter, no LFOs (docs/audio-cuts.md); the model with NOFILT and NOLFO
chan_cut: build_chan_cut/Vaica_chan
build_chan_cut/Vaica_chan: $(CHAN) tb_chan.cpp aica_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw -DAICA_NOFILT -DAICA_NOLFO -DAICA_NONOISE -CFLAGS -DNOFILT -CFLAGS -DNOLFO -CFLAGS -DNONOISE --top-module aica_chan --Mdir build_chan_cut $(CHAN) tb_chan.cpp
# the registers, timers, interrupts and clocks against the model (aica_reg_model.h)
REG = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_reg.sv
reg: build_reg/Vaica_reg
build_reg/Vaica_reg: $(REG) tb_reg.cpp aica_reg_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module aica_reg --Mdir build_reg $(REG) tb_reg.cpp
DSP = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_dsp.sv
dsp: build_dsp/Vaica_dsp
build_dsp/Vaica_dsp: $(DSP) tb_dsp.cpp aica_dsp_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module aica_dsp --Mdir build_dsp $(DSP) tb_dsp.cpp
MIX = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_mix.sv
mix: build_mix/Vaica_mix
build_mix/Vaica_mix: $(MIX) tb_mix.cpp aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module aica_mix --Mdir build_mix $(MIX) tb_mix.cpp
clean:
	rm -rf build_*

TOP = ../../rtl/aica/aica_ram.sv ../../rtl/aica/aica_sdpram.sv ../../rtl/aica/arm7_core.sv ../../rtl/aica/aica_reg.sv \
      ../../rtl/aica/aica_chan.sv ../../rtl/aica/aica_dsp.sv ../../rtl/aica/aica_mix.sv ../../rtl/aica/aica_top.sv
top: build_top/Vaica_top
build_top/Vaica_top: $(TOP) tb_top.cpp aica_model.h aica_dsp_model.h aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module aica_top --Mdir build_top $(TOP) tb_top.cpp

# aica_top with FX = 0 (no effects DSP, no output mixer): the same bench without the effects' parts (make top_nofx; run build_top_nofx/Vaica_top)
top_nofx: build_top_nofx/Vaica_top
build_top_nofx/Vaica_top: $(TOP) tb_top.cpp aica_model.h aica_dsp_model.h aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw -GFX=0 -CFLAGS -DNOFX --top-module aica_top --Mdir build_top_nofx $(TOP) tb_top.cpp

# the whole block as the Pocket builds it: FX = 0, no filter, no LFOs (make top_cut)
top_cut: build_top_cut/Vaica_top
build_top_cut/Vaica_top: $(TOP) tb_top.cpp aica_model.h aica_dsp_model.h aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw -GFX=0 -DAICA_NOFILT -DAICA_NOLFO -DAICA_NONOISE -CFLAGS -DNOFX -CFLAGS -DNOFILT -CFLAGS -DNOLFO -CFLAGS -DNONOISE --top-module aica_top --Mdir build_top_cut $(TOP) tb_top.cpp

# the same bench with the sound RAM behind the SDRAM controller and the chip model (make top_sdr; run build_top_sdr/Vaica_sdr)
# the same with FX = 0 (as the Pocket builds it: the effects DSP's 12-clock answer limit does not apply) and the cut features switched off in the model
top_sdr_cut: build_top_sdr_cut/Vaica_sdr
build_top_sdr_cut/Vaica_sdr: $(TOP) aica_sdr.sv ../../rtl/mem/dc_sdram.sv tb_top.cpp ../mem/sdram_chip.h aica_model.h aica_dsp_model.h aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw -GFX=0 -DAICA_NOFILT -DAICA_NOLFO -DAICA_NONOISE -CFLAGS -DSDR -CFLAGS -DNOFX -CFLAGS -DNOFILT -CFLAGS -DNOLFO -CFLAGS -DNONOISE -CFLAGS -I$(CURDIR)/../mem --top-module aica_sdr --Mdir build_top_sdr_cut $(TOP) aica_sdr.sv ../../rtl/mem/dc_sdram.sv tb_top.cpp
top_sdr: build_top_sdr/Vaica_sdr
build_top_sdr/Vaica_sdr: $(TOP) aica_sdr.sv ../../rtl/mem/dc_sdram.sv tb_top.cpp ../mem/sdram_chip.h aica_model.h aica_dsp_model.h aica_mix_model.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw -CFLAGS -DSDR -CFLAGS -I$(CURDIR)/../mem --top-module aica_sdr --Mdir build_top_sdr $(TOP) aica_sdr.sv ../../rtl/mem/dc_sdram.sv tb_top.cpp

# the whole block as the Pocket builds it, running a real game's sound driver from a sound RAM image (tb_drv.cpp; make drv; run build_drv/Vaica_drv <image>)
drv: build_drv/Vaica_top
build_drv/Vaica_top: $(TOP) tb_drv.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw -GFX=0 -DAICA_NOFILT -DAICA_NOLFO -DAICA_NONOISE --top-module aica_top --Mdir build_drv $(TOP) tb_drv.cpp

# top_sdr_cut with a main-RAM client on the same controller (aica_sdr.sv MTRAFFIC) and optionally the stream buffers (docs/prof-area.md):
#   make top_sdr_mt MT=build_mt_plain MTDEF=-DMTRAFFIC;  make top_sdr_mt MT=build_mt_sb MTDEF="-DMTRAFFIC -DSDR_SB"     (run build_mt_*/Vaica_sdr <seed> <samples>)
MT ?= build_mt_plain
MTDEF ?= -DMTRAFFIC
top_sdr_mt:
	$(VERILATOR) $(VFLAGS) --public-flat-rw -GFX=0 -DAICA_NOFILT -DAICA_NOLFO -DAICA_NONOISE $(MTDEF) -CFLAGS -DSDR -CFLAGS -DNOFX -CFLAGS -DNOFILT -CFLAGS -DNOLFO -CFLAGS -DNONOISE -CFLAGS -I$(CURDIR)/../mem --top-module aica_sdr --Mdir $(MT) $(TOP) aica_sdr.sv ../../rtl/mem/dc_sdram.sv tb_top.cpp
