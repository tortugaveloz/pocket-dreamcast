// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core__Syms.h"
#include "Vsh4_core___024root.h"

// Parameter definitions for Vsh4_core___024root
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__BP;
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__FPU;
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__FIPR_SER;
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__BE;
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__RPE;
constexpr CData/*5:0*/ Vsh4_core___024root::sh4_core__DOT__dec__DOT__T1;
constexpr CData/*5:0*/ Vsh4_core___024root::sh4_core__DOT__dec__DOT__T2;
constexpr CData/*0:0*/ Vsh4_core___024root::sh4_core__DOT__g_fpu__DOT__fpu__DOT__FIPR_SER;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__HXL;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__FQ;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__QB;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__rf__DOT__NR;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__g_fpu__DOT__fpu__DOT__CD;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__g_fpu__DOT__fpu__DOT__OVW;
constexpr IData/*31:0*/ Vsh4_core___024root::sh4_core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__CHAIN_D;


void Vsh4_core___024root___ctor_var_reset(Vsh4_core___024root* vlSelf);

Vsh4_core___024root::Vsh4_core___024root(Vsh4_core__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vsh4_core___024root___ctor_var_reset(this);
}

void Vsh4_core___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vsh4_core___024root::~Vsh4_core___024root() {
}
