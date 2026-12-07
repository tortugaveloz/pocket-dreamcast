# Source this to get the local toolchain (verilator, SH-4 binutils/gcc/qemu) on the path.
export PATH=$HOME/local/usr/bin:$PATH
export VERILATOR_ROOT=$HOME/local/usr/share/verilator
export LD_LIBRARY_PATH=$HOME/local/usr/lib/x86_64-linux-gnu:$HOME/local/usr/lib:$LD_LIBRARY_PATH
export SH4=sh4-linux-gnu
export QUARTUS_BIN=${QUARTUS_BIN:-$HOME/altera/25.1std/quartus/bin}
export QEMU=$HOME/local/usr/bin/qemu-sh4
