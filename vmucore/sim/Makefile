# the VMU core's benches (Verilator).  make dec | make core ; run build_*/V...
VERILATOR ?= $(HOME)/local/usr/bin/verilator
export VERILATOR_ROOT ?= $(HOME)/local/usr/share/verilator
VFLAGS = -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 -CFLAGS -O2 -CFLAGS -std=c++17
R = ../rtl

dec: build_dec/Vvmu_dec
build_dec/Vvmu_dec: $(R)/vmu_dec.sv tb_dec.cpp lc86_iss.h
	$(VERILATOR) $(VFLAGS) --top-module vmu_dec --Mdir build_dec $(R)/vmu_dec.sv tb_dec.cpp
core: build_core/Vvmu_core
build_core/Vvmu_core: $(R)/vmu_dec.sv $(R)/vmu_core.sv tb_vmu.cpp lc86_iss.h
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module vmu_core --Mdir build_core $(R)/vmu_dec.sv $(R)/vmu_core.sv tb_vmu.cpp
clean:
	rm -rf build_dec build_core build_fmt build_sys build_game
fmt: build_fmt/Vvmu_fmt
build_fmt/Vvmu_fmt: $(R)/vmu_fmt.sv tb_fmt.cpp
	$(VERILATOR) $(VFLAGS) --top-module vmu_fmt --Mdir build_fmt $(R)/vmu_fmt.sv tb_fmt.cpp
sys: build_sys/Vvmu_sim_top
build_sys/Vvmu_sim_top: $(R)/vmu_dec.sv $(R)/vmu_core.sv $(R)/vmu_clk.sv $(R)/vmu_fmt.sv $(R)/vmu_audio.sv $(R)/vmu_sys.sv $(R)/vmu_video.sv $(R)/vmu_settings.sv vmu_sim_top.sv tb_sys.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module vmu_sim_top -GSPEED=64 --Mdir build_sys $(R)/vmu_dec.sv $(R)/vmu_core.sv $(R)/vmu_clk.sv $(R)/vmu_fmt.sv $(R)/vmu_audio.sv $(R)/vmu_sys.sv $(R)/vmu_video.sv $(R)/vmu_settings.sv vmu_sim_top.sv tb_sys.cpp
iss_run: iss_run.cpp lc86_iss.h
	g++ -O2 -std=c++17 -Wno-unused-result -o iss_run iss_run.cpp
game: build_game/Vvmu_sim_top
build_game/Vvmu_sim_top: $(R)/vmu_dec.sv $(R)/vmu_core.sv $(R)/vmu_clk.sv $(R)/vmu_fmt.sv $(R)/vmu_audio.sv $(R)/vmu_sys.sv $(R)/vmu_video.sv $(R)/vmu_settings.sv vmu_sim_top.sv tb_game.cpp
	$(VERILATOR) $(VFLAGS) --public-flat-rw --top-module vmu_sim_top -GSPEED=16 --Mdir build_game $(R)/vmu_dec.sv $(R)/vmu_core.sv $(R)/vmu_clk.sv $(R)/vmu_fmt.sv $(R)/vmu_audio.sv $(R)/vmu_sys.sv $(R)/vmu_video.sv $(R)/vmu_settings.sv vmu_sim_top.sv tb_game.cpp
