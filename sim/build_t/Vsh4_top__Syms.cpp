// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vsh4_top__pch.h"
#include "Vsh4_top.h"
#include "Vsh4_top___024root.h"
#include "Vsh4_top_sh4_decode.h"

// FUNCTIONS
Vsh4_top__Syms::~Vsh4_top__Syms()
{
}

Vsh4_top__Syms::Vsh4_top__Syms(VerilatedContext* contextp, const char* namep, Vsh4_top* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
    , TOP__sh4_top__DOT__core__DOT__dec{this, Verilated::catName(namep, "sh4_top.core.dec")}
    , TOP__sh4_top__DOT__core__DOT__decs{this, Verilated::catName(namep, "sh4_top.core.decs")}
    , TOP__sh4_top__DOT__core__DOT__decs2{this, Verilated::catName(namep, "sh4_top.core.decs2")}
{
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-12);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    TOP.__PVT__sh4_top__DOT__core__DOT__dec = &TOP__sh4_top__DOT__core__DOT__dec;
    TOP.__PVT__sh4_top__DOT__core__DOT__decs = &TOP__sh4_top__DOT__core__DOT__decs;
    TOP.__PVT__sh4_top__DOT__core__DOT__decs2 = &TOP__sh4_top__DOT__core__DOT__decs2;
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    TOP__sh4_top__DOT__core__DOT__dec.__Vconfigure(true);
    TOP__sh4_top__DOT__core__DOT__decs.__Vconfigure(false);
    TOP__sh4_top__DOT__core__DOT__decs2.__Vconfigure(false);
}
