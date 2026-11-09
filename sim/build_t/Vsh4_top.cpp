// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vsh4_top__pch.h"

//============================================================
// Constructors

Vsh4_top::Vsh4_top(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vsh4_top__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst_n{vlSymsp->TOP.rst_n}
    , man_rst_n{vlSymsp->TOP.man_rst_n}
    , big_endian{vlSymsp->TOP.big_endian}
    , irq_req{vlSymsp->TOP.irq_req}
    , irq_lvl{vlSymsp->TOP.irq_lvl}
    , nmi_req{vlSymsp->TOP.nmi_req}
    , nmi_bl_en{vlSymsp->TOP.nmi_bl_en}
    , irq_ack{vlSymsp->TOP.irq_ack}
    , irq_ack_nmi{vlSymsp->TOP.irq_ack_nmi}
    , sleeping{vlSymsp->TOP.sleeping}
    , rd_req{vlSymsp->TOP.rd_req}
    , rd_burst{vlSymsp->TOP.rd_burst}
    , rd_ready{vlSymsp->TOP.rd_ready}
    , rd_valid{vlSymsp->TOP.rd_valid}
    , rd_last{vlSymsp->TOP.rd_last}
    , wr_req{vlSymsp->TOP.wr_req}
    , wr_be{vlSymsp->TOP.wr_be}
    , wr_burst{vlSymsp->TOP.wr_burst}
    , wr_last{vlSymsp->TOP.wr_last}
    , wr_ready{vlSymsp->TOP.wr_ready}
    , ret_n{vlSymsp->TOP.ret_n}
    , trc_v{vlSymsp->TOP.trc_v}
    , irq_code{vlSymsp->TOP.irq_code}
    , rd_addr{vlSymsp->TOP.rd_addr}
    , wr_addr{vlSymsp->TOP.wr_addr}
    , dbg_pc{vlSymsp->TOP.dbg_pc}
    , trc_pc{vlSymsp->TOP.trc_pc}
    , rd_data{vlSymsp->TOP.rd_data}
    , wr_data{vlSymsp->TOP.wr_data}
    , __PVT__sh4_top__DOT__core__DOT__dec{vlSymsp->TOP.__PVT__sh4_top__DOT__core__DOT__dec}
    , __PVT__sh4_top__DOT__core__DOT__decs{vlSymsp->TOP.__PVT__sh4_top__DOT__core__DOT__decs}
    , __PVT__sh4_top__DOT__core__DOT__decs2{vlSymsp->TOP.__PVT__sh4_top__DOT__core__DOT__decs2}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vsh4_top::Vsh4_top(const char* _vcname__)
    : Vsh4_top(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vsh4_top::~Vsh4_top() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vsh4_top___024root___eval_debug_assertions(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG
void Vsh4_top___024root___eval_static(Vsh4_top___024root* vlSelf);
void Vsh4_top___024root___eval_initial(Vsh4_top___024root* vlSelf);
void Vsh4_top___024root___eval_settle(Vsh4_top___024root* vlSelf);
void Vsh4_top___024root___eval(Vsh4_top___024root* vlSelf);

void Vsh4_top::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vsh4_top::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vsh4_top___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vsh4_top___024root___eval_static(&(vlSymsp->TOP));
        Vsh4_top___024root___eval_initial(&(vlSymsp->TOP));
        Vsh4_top___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vsh4_top___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vsh4_top::eventsPending() { return false; }

uint64_t Vsh4_top::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vsh4_top::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vsh4_top___024root___eval_final(Vsh4_top___024root* vlSelf);

VL_ATTR_COLD void Vsh4_top::final() {
    Vsh4_top___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vsh4_top::hierName() const { return vlSymsp->name(); }
const char* Vsh4_top::modelName() const { return "Vsh4_top"; }
unsigned Vsh4_top::threads() const { return 1; }
void Vsh4_top::prepareClone() const { contextp()->prepareClone(); }
void Vsh4_top::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vsh4_top::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vsh4_top::trace()' called on model that was Verilated without --trace option");
}
