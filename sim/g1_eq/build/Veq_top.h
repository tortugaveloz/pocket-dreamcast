// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VEQ_TOP_H_
#define VERILATED_VEQ_TOP_H_  // guard

#include "verilated.h"

class Veq_top__Syms;
class Veq_top___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Veq_top VL_NOT_FINAL : public VerilatedModel {
  private:
    // Symbol table holding complete model state (owned by this class)
    Veq_top__Syms* const vlSymsp;

  public:

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&clk,0,0);
    VL_IN8(&rst,0,0);
    VL_IN8(&p_sel,0,0);
    VL_IN8(&p_we,0,0);
    VL_IN8(&p_rdone,0,0);
    VL_IN8(&p_be,3,0);
    VL_IN8(&m_rd_ready,0,0);
    VL_IN8(&m_rd_valid,0,0);
    VL_IN8(&m_wr_ready,0,0);
    VL_IN8(&disc_present,0,0);
    VL_IN8(&disc_done,0,0);
    VL_OUT8(&a_hit,0,0);
    VL_OUT8(&b_hit,0,0);
    VL_OUT8(&a_icmd,0,0);
    VL_OUT8(&b_icmd,0,0);
    VL_OUT8(&a_idma,0,0);
    VL_OUT8(&b_idma,0,0);
    VL_OUT8(&a_rreq,0,0);
    VL_OUT8(&b_rreq,0,0);
    VL_OUT8(&a_wreq,0,0);
    VL_OUT8(&b_wreq,0,0);
    VL_OUT8(&a_dreq,0,0);
    VL_OUT8(&b_dreq,0,0);
    VL_OUT8(&a_dcnt,6,0);
    VL_OUT8(&b_dcnt,6,0);
    VL_IN16(&p_addr,11,2);
    VL_IN16(&p_raddr,11,2);
    VL_IN(&p_wdata,31,0);
    VL_OUT(&a_rdata,31,0);
    VL_OUT(&b_rdata,31,0);
    VL_OUT(&a_raddr,23,3);
    VL_OUT(&b_raddr,23,3);
    VL_OUT(&a_waddr,23,3);
    VL_OUT(&b_waddr,23,3);
    VL_OUT(&a_dfad,23,0);
    VL_OUT(&b_dfad,23,0);
    VL_IN64(&m_rd_data,63,0);
    VL_OUT64(&a_wdata,63,0);
    VL_OUT64(&b_wdata,63,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Veq_top___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Veq_top(VerilatedContext* contextp, const char* name = "TOP");
    explicit Veq_top(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Veq_top();
  private:
    VL_UNCOPYABLE(Veq_top);  ///< Copying not allowed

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
