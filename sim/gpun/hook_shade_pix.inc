auto HOOK = [&](long c) { d->in_pix = (c * 13) & 1023; };   // hazard-free pixel places (HOLD = 0: a pixel is never sent twice within five clocks)
