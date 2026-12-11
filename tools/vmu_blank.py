#!/usr/bin/env python3
"""vmu_blank.py <out.bin> : an empty memory card (VMU) image of 128 KiB, the layout dc_maple writes when it finds no format mark
(docs/periph.md 1.2; sources: Comstedt's VMU flash page, the reference emulator's empty card). The 200 user blocks are zero."""
import struct, sys
img = bytearray(131072)
fat = [0xFFFC] * 256
fat[241] = 0xFFFA                                   # the directory's chain 253 -> 252 ... -> 241 (end)
for b in range(242, 254): fat[b] = b - 1
fat[254] = fat[255] = 0xFFFA                        # the FAT and the root block
img[254 * 512:255 * 512] = struct.pack('<256H', *fat)
r = 255 * 512
img[r:r + 16] = b'\x55' * 16                        # formatted
img[r + 0x10:r + 0x15] = bytes([1, 0xFF, 0xFF, 0xFF, 0x64])      # custom colour on: blue, green, red, alpha
img[r + 0x30:r + 0x38] = bytes([0x19, 0x98, 0x11, 0x27, 0x00, 0x00, 0x59, 0x04])   # 1998-11-27 00:00:59 (BCD), Thursday
img[r + 0x40:r + 0x58] = struct.pack('<12H', 255, 0, 255, 254, 1, 253, 13, 5, 200, 31, 0, 0x80)
open(sys.argv[1], 'wb').write(img)
