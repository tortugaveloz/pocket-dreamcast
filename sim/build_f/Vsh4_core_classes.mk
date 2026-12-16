# Verilated -*- Makefile -*-
# DESCRIPTION: Verilator output: Make include file with class lists
#
# This file lists generated Verilated files, for including in higher level makefiles.
# See Vsh4_core.mk for the caller.

### Switches...
# C11 constructs required?  0/1 (always on now)
VM_C11 = 1
# Timing enabled?  0/1
VM_TIMING = 0
# Coverage output mode?  0/1 (from --coverage)
VM_COVERAGE = 0
# Parallel builds?  0/1 (from --output-split)
VM_PARALLEL_BUILDS = 1
# Tracing output mode?  0/1 (from --trace/--trace-fst)
VM_TRACE = 0
# Tracing output mode in VCD format?  0/1 (from --trace)
VM_TRACE_VCD = 0
# Tracing output mode in FST format?  0/1 (from --trace-fst)
VM_TRACE_FST = 0

### Object file lists...
# Generated module classes, fast-path, compile with highest optimization
VM_CLASSES_FAST += \
	Vsh4_core \
	Vsh4_core___024root__DepSet_h7055717c__0 \
	Vsh4_core___024root__DepSet_h7055717c__1 \
	Vsh4_core___024root__DepSet_h7055717c__2 \
	Vsh4_core___024root__DepSet_h349aa3d3__0 \
	Vsh4_core___024root__DepSet_h349aa3d3__1 \

# Generated module classes, non-fast-path, compile with low/medium optimization
VM_CLASSES_SLOW += \
	Vsh4_core__ConstPool_0 \
	Vsh4_core___024root__Slow \
	Vsh4_core___024root__DepSet_h7055717c__0__Slow \
	Vsh4_core___024root__DepSet_h349aa3d3__0__Slow \
	Vsh4_core_sh4_pkg__Slow \
	Vsh4_core_sh4_pkg__DepSet_ha339900b__0__Slow \
	Vsh4_core_sh4_fp_pkg__Slow \
	Vsh4_core_sh4_fp_pkg__DepSet_hef5ddda1__0__Slow \

# Generated support classes, fast-path, compile with highest optimization
VM_SUPPORT_FAST += \
	Vsh4_core__Dpi \

# Generated support classes, non-fast-path, compile with low/medium optimization
VM_SUPPORT_SLOW += \
	Vsh4_core__Syms \

# Global classes, need linked once per executable, fast-path, compile with highest optimization
VM_GLOBAL_FAST += \
	verilated \
	verilated_dpi \
	verilated_threads \

# Global classes, need linked once per executable, non-fast-path, compile with low/medium optimization
VM_GLOBAL_SLOW += \


# Verilated -*- Makefile -*-
