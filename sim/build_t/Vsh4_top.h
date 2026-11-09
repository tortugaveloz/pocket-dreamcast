// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VSH4_TOP_H_
#define VERILATED_VSH4_TOP_H_  // guard

#include "verilated.h"

class Vsh4_top__Syms;
class Vsh4_top___024root;
class Vsh4_top_sh4_decode;


// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Vsh4_top VL_NOT_FINAL : public VerilatedModel {
  private:
    // Symbol table holding complete model state (owned by this class)
    Vsh4_top__Syms* const vlSymsp;

  public:

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&clk,0,0);
    VL_IN8(&rst_n,0,0);
    VL_IN8(&man_rst_n,0,0);
    VL_IN8(&big_endian,0,0);
    VL_IN8(&irq_req,0,0);
    VL_IN8(&irq_lvl,3,0);
    VL_IN8(&nmi_req,0,0);
    VL_IN8(&nmi_bl_en,0,0);
    VL_OUT8(&irq_ack,0,0);
    VL_OUT8(&irq_ack_nmi,0,0);
    VL_OUT8(&sleeping,0,0);
    VL_OUT8(&rd_req,0,0);
    VL_OUT8(&rd_burst,0,0);
    VL_IN8(&rd_ready,0,0);
    VL_IN8(&rd_valid,0,0);
    VL_IN8(&rd_last,0,0);
    VL_OUT8(&wr_req,0,0);
    VL_OUT8(&wr_be,7,0);
    VL_OUT8(&wr_burst,0,0);
    VL_OUT8(&wr_last,0,0);
    VL_IN8(&wr_ready,0,0);
    VL_OUT8(&ret_n,1,0);
    VL_OUT8(&trc_v,0,0);
    VL_IN16(&irq_code,11,0);
    VL_OUT(&rd_addr,28,0);
    VL_OUT(&wr_addr,28,0);
    VL_OUT(&dbg_pc,31,0);
    VL_OUT(&trc_pc,31,0);
    VL_IN64(&rd_data,63,0);
    VL_OUT64(&wr_data,63,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.
    Vsh4_top_sh4_decode* const __PVT__sh4_top__DOT__core__DOT__dec;
    Vsh4_top_sh4_decode* const __PVT__sh4_top__DOT__core__DOT__decs;
    Vsh4_top_sh4_decode* const __PVT__sh4_top__DOT__core__DOT__decs2;

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Vsh4_top___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Vsh4_top(VerilatedContext* contextp, const char* name = "TOP");
    explicit Vsh4_top(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Vsh4_top();
  private:
    VL_UNCOPYABLE(Vsh4_top);  ///< Copying not allowed

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedVcdC* tfp, int levels, int options = 0);
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
};

#endif  // guard
