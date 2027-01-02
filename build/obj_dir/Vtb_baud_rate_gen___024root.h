// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_baud_rate_gen.h for the primary calling header

#ifndef VERILATED_VTB_BAUD_RATE_GEN___024ROOT_H_
#define VERILATED_VTB_BAUD_RATE_GEN___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_baud_rate_gen__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_baud_rate_gen___024root final {
  public:

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__clk;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__rst_n;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__en;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__rx_clk_expect;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__tx_clk_expect;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__dut__DOT__rx_clk;
    ::CData/*0:0*/ tb_baud_rate_gen__DOT__dut__DOT__tx_clk;
    ::CData/*7:0*/ tb_baud_rate_gen__DOT__dut__DOT__tx_ctr;
    ::CData/*6:0*/ tb_baud_rate_gen__DOT__dut__DOT__rx_ctr;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0;
    ::CData/*0:0*/ __Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__rst_n__0;
    ::IData/*31:0*/ tb_baud_rate_gen__DOT__rx_cnt;
    ::IData/*31:0*/ tb_baud_rate_gen__DOT__tx_cnt;
    ::IData/*31:0*/ __Vi;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggeredAcc;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;
    ::VlUnpacked<::CData/*0:0*/, 2> __VtraceActivity;

    // NOT TRIVIALLY CONSTRUCTIBLE STATE
    union {
        struct {
            ::VlDelayScheduler __VdlySched;
            ::VlTriggerScheduler __VtrigSched_h28af70b9__0;
            ::VlTriggerScheduler __VtrigSched_h28af7180__0;
        } __Vnontrivs;
    };

    // INTERNAL VARIABLES
    Vtb_baud_rate_gen__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_baud_rate_gen___024root(Vtb_baud_rate_gen__Syms* symsp, const char* namep);
    ~Vtb_baud_rate_gen___024root();
    VL_UNCOPYABLE(Vtb_baud_rate_gen___024root);
    VL_UNMOVABLE(Vtb_baud_rate_gen___024root);

    // INTERNAL METHODS
};


#endif  // guard
