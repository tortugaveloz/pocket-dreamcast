# Verilated -*- Makefile -*-
# DESCRIPTION: Verilator output: Make include file with class lists
#
# This file lists generated Verilated files, for including in higher level makefiles.
# See Vsh4_top.mk for the caller.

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
	Vsh4_top \
	Vsh4_top___024root__DepSet_h47c56525__0 \
	Vsh4_top___024root__DepSet_h47c56525__1 \
	Vsh4_top___024root__DepSet_h3bb31917__0 \
	Vsh4_top_sh4_decode__DepSet_had32afd3__0 \
	Vsh4_top_sh4_decode__DepSet_had32afd3__1 \
	Vsh4_top_sh4_decode__DepSet_had32afd3__2 \

# Generated module classes, non-fast-path, compile with low/medium optimization
VM_CLASSES_SLOW += \
	Vsh4_top__ConstPool_0 \
	Vsh4_top___024root__Slow \
	Vsh4_top___024root__DepSet_h47c56525__0__Slow \
	Vsh4_top___024root__DepSet_h3bb31917__0__Slow \
	Vsh4_top_sh4_decode__Slow \
	Vsh4_top_sh4_decode__DepSet_h2221d30d__0__Slow \

# Generated support classes, fast-path, compile with highest optimization
VM_SUPPORT_FAST += \

# Generated support classes, non-fast-path, compile with low/medium optimization
VM_SUPPORT_SLOW += \
	Vsh4_top__Syms \

# Global classes, need linked once per executable, fast-path, compile with highest optimization
VM_GLOBAL_FAST += \
	verilated \
	verilated_threads \

# Global classes, need linked once per executable, non-fast-path, compile with low/medium optimization
VM_GLOBAL_SLOW += \


# Verilated -*- Makefile -*-
