// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Veq_top.h for the primary calling header

#include "Veq_top__pch.h"
#include "Veq_top__Syms.h"
#include "Veq_top___024root.h"

void Veq_top___024root___ctor_var_reset(Veq_top___024root* vlSelf);

Veq_top___024root::Veq_top___024root(Veq_top__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Veq_top___024root___ctor_var_reset(this);
}

void Veq_top___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Veq_top___024root::~Veq_top___024root() {
}
