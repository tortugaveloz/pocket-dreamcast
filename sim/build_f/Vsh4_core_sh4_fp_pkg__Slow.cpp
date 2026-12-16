// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core__Syms.h"
#include "Vsh4_core_sh4_fp_pkg.h"

// Parameter definitions for Vsh4_core_sh4_fp_pkg
constexpr CData/*7:0*/ Vsh4_core_sh4_fp_pkg::INFO_NONE;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::QNAN;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FE;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FV;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FZ;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FO;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FU;
constexpr IData/*31:0*/ Vsh4_core_sh4_fp_pkg::FI;


void Vsh4_core_sh4_fp_pkg___ctor_var_reset(Vsh4_core_sh4_fp_pkg* vlSelf);

Vsh4_core_sh4_fp_pkg::Vsh4_core_sh4_fp_pkg(Vsh4_core__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vsh4_core_sh4_fp_pkg___ctor_var_reset(this);
}

void Vsh4_core_sh4_fp_pkg::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vsh4_core_sh4_fp_pkg::~Vsh4_core_sh4_fp_pkg() {
}
