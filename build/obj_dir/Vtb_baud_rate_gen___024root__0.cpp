// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_baud_rate_gen.h for the primary calling header

#include "Vtb_baud_rate_gen__pch.h"

VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__0(Vtb_baud_rate_gen___024root* vlSelf);
VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__1(Vtb_baud_rate_gen___024root* vlSelf);
VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__2(Vtb_baud_rate_gen___024root* vlSelf);

void Vtb_baud_rate_gen___024root___eval_initial(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_initial\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        vlSymsp->_vm_contextp__->dumpfile("../wf/baud_rate_gen.vcd"s);
        vlSymsp->_traceDumpOpen();
    }
    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_baud_rate_gen___024root___eval_sample(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_sample\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

bool Vtb_baud_rate_gen___024root___eval_ico(Vtb_baud_rate_gen___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_ico\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_baud_rate_gen___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_baud_rate_gen___024root___timing_ready(Vtb_baud_rate_gen___024root* vlSelf);
void Vtb_baud_rate_gen___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vtb_baud_rate_gen___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vtb_baud_rate_gen___024root___timing_resume(Vtb_baud_rate_gen___024root* vlSelf);

bool Vtb_baud_rate_gen___024root___eval_act(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_act\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (::QData)((::IData)(
                                                            (((((~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk)) 
                                                                & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0)) 
                                                               << 3U) 
                                                              | (vlSelfRef.__Vnontrivs.__VdlySched.awaitingCurrentTime() 
                                                                 << 2U)) 
                                                             | ((((~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__rst_n)) 
                                                                  & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__rst_n__0)) 
                                                                 << 1U) 
                                                                | ((::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk) 
                                                                   & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0 
            = vlSelfRef.tb_baud_rate_gen__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__rst_n__0 
            = vlSelfRef.tb_baud_rate_gen__DOT__rst_n;
    }
    Vtb_baud_rate_gen___024root___timing_ready(vlSelf);
    Vtb_baud_rate_gen___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_baud_rate_gen___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_baud_rate_gen___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_baud_rate_gen___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_baud_rate_gen___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_baud_rate_gen___024root___eval_inact(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_inact\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__Vnontrivs.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("../tb/tb_baud_rate_gen.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_baud_rate_gen___024root___nba_sequent__TOP__0(Vtb_baud_rate_gen___024root* vlSelf);
void Vtb_baud_rate_gen___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vtb_baud_rate_gen___024root___eval_nba(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_nba\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_baud_rate_gen___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_baud_rate_gen___024root___nba_sequent__TOP__0(vlSelf);
                vlSelfRef.__VtraceActivity[1U] = 1U;
            }
        }
        Vtb_baud_rate_gen___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_baud_rate_gen___024root___eval_obs(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_obs\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_baud_rate_gen___024root___eval_react(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_react\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_baud_rate_gen___024root___eval_postponed(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_postponed\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__0(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_baud_rate_gen__DOT__clk = 0U;
    while (true) {
        co_await vlSelfRef.__Vnontrivs.__VdlySched.delay(0x00000000000003e8ULL, 
                                                         nullptr, 
                                                         "../tb/tb_baud_rate_gen.sv", 
                                                         26);
        vlSelfRef.tb_baud_rate_gen__DOT__clk = (1U 
                                                & (~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk)));
    }
    co_return;
}

void Vtb_baud_rate_gen___024root____VbeforeTrig_h28af70b9__0(Vtb_baud_rate_gen___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__1(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::IData/*31:0*/ tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0x000000ecU;
    while (VL_LTS_III(32, 0U, tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_baud_rate_gen___024root____VbeforeTrig_h28af70b9__0(vlSelf, 
                                                                "@(posedge tb_baud_rate_gen.clk)");
        co_await vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.trigger(0U, 
                                                                         nullptr, 
                                                                         "@(posedge tb_baud_rate_gen.clk)", 
                                                                         "../tb/tb_baud_rate_gen.sv", 
                                                                         30);
        tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_baud_rate_gen__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (::IData)(1U));
    }
    VL_FINISH_MT("../tb/tb_baud_rate_gen.sv", 31, "");
    co_return;
}

void Vtb_baud_rate_gen___024root____VbeforeTrig_h28af7180__0(Vtb_baud_rate_gen___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__2(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_baud_rate_gen__DOT__en = 0U;
    vlSelfRef.tb_baud_rate_gen__DOT__rst_n = 0U;
    Vtb_baud_rate_gen___024root____VbeforeTrig_h28af7180__0(vlSelf, 
                                                            "@(negedge tb_baud_rate_gen.clk)");
    co_await vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_baud_rate_gen.clk)", 
                                                                     "../tb/tb_baud_rate_gen.sv", 
                                                                     49);
    vlSelfRef.tb_baud_rate_gen__DOT__en = 1U;
    vlSelfRef.tb_baud_rate_gen__DOT__rst_n = 1U;
    co_return;
}

bool Vtb_baud_rate_gen___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___trigger_anySet__ico\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

bool Vtb_baud_rate_gen___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___trigger_anySet__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vtb_baud_rate_gen___024root___nba_sequent__TOP__0(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___nba_sequent__TOP__0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1;
    __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1 = 0;
    ::CData/*0:0*/ __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3;
    __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3 = 0;
    ::CData/*7:0*/ __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4 = 0;
    ::CData/*6:0*/ __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5 = 0;
    ::CData/*0:0*/ __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6 = 0;
    ::CData/*0:0*/ __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7 = 0;
    // Body
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4 
        = vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5 
        = vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6 
        = vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk;
    __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7 
        = vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk;
    __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1 
        = vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect;
    __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3 
        = vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect;
    if (vlSelfRef.tb_baud_rate_gen__DOT__rst_n) {
        if (vlSelfRef.tb_baud_rate_gen__DOT__en) {
            __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4 
                = (0x000000ffU & ((::IData)(1U) + (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr)));
            if ((0x000000eaU < ((::IData)(1U) + (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr)))) {
                __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4 = 0U;
                __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6 
                    = (1U & (~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk)));
            }
            __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5 
                = (0x0000007fU & ((::IData)(1U) + (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr)));
            if ((0x00000075U < ((::IData)(1U) + (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr)))) {
                __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5 = 0U;
                __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7 
                    = (1U & (~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk)));
            }
            if ((0x000000eaU >= ((::IData)(1U) + vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt))) {
                vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt 
                    = ((::IData)(1U) + vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt);
            } else {
                __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1 
                    = (1U & (~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect)));
                if (vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON)) {
                    if (VL_LIKELY((((::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk) 
                                    == (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect))))) {
                        if (VL_UNLIKELY((vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_PASS_ON_NONVACUOUS)))) {
                            VL_WRITEF_NX("PASS: TX clock is correct.\n",0);
                        }
                    } else if (VL_UNLIKELY((vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_FAIL_ON)))) {
                        VL_WRITEF_NX("[%0t] %%Error: tb_baud_rate_gen.sv:71: Assertion failed in %m: FAIL: TX clock is incorrect. DUT = %b, expected = %b.\n",5, 'M',vlSymsp->__Vm_topNames[1].c_str(),"tx_clk_correct_a", 'T',-9
                                     , '#',64,VL_TIME_UNITED_Q(1000)
                                     , '#',1,(::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk)
                                     , '#',1,vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect);
                        VL_STOP_MT("../tb/tb_baud_rate_gen.sv", 71, "");
                    }
                }
                vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt = 0U;
            }
            if ((0x00000075U >= ((::IData)(1U) + vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt))) {
                vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt 
                    = ((::IData)(1U) + vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt);
            } else {
                __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3 
                    = (1U & (~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect)));
                if (vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON)) {
                    if (VL_LIKELY((((::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk) 
                                    == (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect))))) {
                        if (VL_UNLIKELY((vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_PASS_ON_NONVACUOUS)))) {
                            VL_WRITEF_NX("PASS: RX clock is correct.\n",0);
                        }
                    } else if (VL_UNLIKELY((vlSymsp->_vm_contextp__->assertCtlGet<2, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_FAIL_ON)))) {
                        VL_WRITEF_NX("[%0t] %%Error: tb_baud_rate_gen.sv:81: Assertion failed in %m: FAIL: RX clock is incorrect. DUT = %b, expected = %b.\n",5, 'M',vlSymsp->__Vm_topNames[1].c_str(),"rx_clk_correct_a", 'T',-9
                                     , '#',64,VL_TIME_UNITED_Q(1000)
                                     , '#',1,(::IData)(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk)
                                     , '#',1,vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect);
                        VL_STOP_MT("../tb/tb_baud_rate_gen.sv", 81, "");
                    }
                }
                vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt = 0U;
            }
        }
    } else {
        __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4 = 0U;
        __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5 = 0U;
        __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6 = 0U;
        __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7 = 0U;
        __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3 = 0U;
        __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1 = 0U;
        vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt = 0U;
        vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt = 0U;
    }
    vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr 
        = __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_ctr_4;
    vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr 
        = __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_ctr_5;
    vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect 
        = __Vdly__tb_baud_rate_gen__DOT__tx_clk_expect_1;
    vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk 
        = __Vdly__tb_baud_rate_gen__DOT__dut__DOT__tx_clk_6;
    vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect 
        = __Vdly__tb_baud_rate_gen__DOT__rx_clk_expect_3;
    vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk 
        = __Vdly__tb_baud_rate_gen__DOT__dut__DOT__rx_clk_7;
}

void Vtb_baud_rate_gen___024root___timing_ready(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___timing_ready\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((1ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.ready(
                                                              "@(posedge tb_baud_rate_gen.clk)");
    }
    if ((((8ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.ready(
                                                              "@(negedge tb_baud_rate_gen.clk)");
    }
}

void Vtb_baud_rate_gen___024root___timing_resume(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___timing_resume\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.moveToResumeQueue(
                                                                      "@(posedge tb_baud_rate_gen.clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.moveToResumeQueue(
                                                                      "@(negedge tb_baud_rate_gen.clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.resume(
                                                           "@(posedge tb_baud_rate_gen.clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.resume(
                                                           "@(negedge tb_baud_rate_gen.clk)");
    if ((((4ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VdlySched.resume();
    }
}

void Vtb_baud_rate_gen___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_baud_rate_gen___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_baud_rate_gen___024root____VbeforeTrig_h28af70b9__0(Vtb_baud_rate_gen___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root____VbeforeTrig_h28af70b9__0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (::QData)((::IData)(((((~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk)) 
                                        & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0)) 
                                       << 3U) | ((::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk) 
                                                 & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0))))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0 
        = vlSelfRef.tb_baud_rate_gen__DOT__clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_baud_rate_gen___024root____VbeforeTrig_h28af7180__0(Vtb_baud_rate_gen___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root____VbeforeTrig_h28af7180__0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (::QData)((::IData)(((((~ (::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk)) 
                                        & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0)) 
                                       << 3U) | ((::IData)(vlSelfRef.tb_baud_rate_gen__DOT__clk) 
                                                 & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0))))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_baud_rate_gen__DOT__clk__0 
        = vlSelfRef.tb_baud_rate_gen__DOT__clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af70b9__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h28af7180__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_baud_rate_gen___024root___eval_debug_assertions(Vtb_baud_rate_gen___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root___eval_debug_assertions\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
