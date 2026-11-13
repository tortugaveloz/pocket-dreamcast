#!/usr/bin/env python3
"""bringup_hash.py <boot ROM image> : the hash dc_bringup_core computes over the first 2 MiB (64-bit little-endian beats, h = rotl(h, 1) ^ beat),
as a Verilog literal for the BIOS_HASH macro."""
import struct, sys
d = open(sys.argv[1], 'rb').read()[:1 << 21]
h = 0
for (b,) in struct.iter_unpack('<Q', d):
    h = ((h << 1) | (h >> 63)) & (2**64 - 1)
    h ^= b
print("64'h%016x" % h)
