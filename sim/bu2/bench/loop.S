#include "inc.S"
        .text
kernel: /* the minimal loop: dt + bf/s + slot: 3 instr / iteration */
1:      dt      r6
        bf/s    1b
        nop
