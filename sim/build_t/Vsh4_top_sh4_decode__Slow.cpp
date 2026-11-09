// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top_sh4_decode.h"

void Vsh4_top_sh4_decode___ctor_var_reset(Vsh4_top_sh4_decode* vlSelf);

Vsh4_top_sh4_decode::Vsh4_top_sh4_decode(Vsh4_top__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vsh4_top_sh4_decode___ctor_var_reset(this);
}

void Vsh4_top_sh4_decode::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vsh4_top_sh4_decode::~Vsh4_top_sh4_decode() {
}
