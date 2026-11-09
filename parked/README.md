Parked work (not part of the build).

`sh4_mmu.sv`: first draft of the UTLB/ITLB/MMUCR/LDTLB block (64-entry unified TLB with shared CAM, 4-entry ITLB with hardware
refill, memory-mapped TLB arrays). It lints but was never simulated or compiled in Quartus: the MMU is a later, separately
measured stage (docs/area.md).
