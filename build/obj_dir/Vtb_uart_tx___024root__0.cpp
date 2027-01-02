// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_uart_tx.h for the primary calling header

#include "Vtb_uart_tx__pch.h"

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__0(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__2(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__4(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5(Vtb_uart_tx___024root* vlSelf);
VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__6(Vtb_uart_tx___024root* vlSelf);

void Vtb_uart_tx___024root___eval_initial(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__4(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5(vlSelf);
    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__6(vlSelf);
}

void Vtb_uart_tx___024root___eval_sample(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_sample\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_data;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_valid_2 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_data;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_valid_5 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_data;
    vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_valid_8 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid;
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

bool Vtb_uart_tx___024root___eval_ico(Vtb_uart_tx___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_ico\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_uart_tx___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_uart_tx___024root___timing_ready(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vtb_uart_tx___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);
void Vtb_uart_tx___024root___timing_resume(Vtb_uart_tx___024root* vlSelf);

bool Vtb_uart_tx___024root___eval_act(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_act\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        ::CData/*0:0*/ __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_he2efe451__0;
        __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_he2efe451__0 = 0;
        __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_he2efe451__0 
            = ((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
               & ((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
                  & (0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)));
        vlSelfRef.__VactTriggered[0U] = (::QData)((::IData)(
                                                            (((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk)) 
                                                                & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0)) 
                                                               << 0x0000000aU) 
                                                              | ((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk)) 
                                                                   & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0)) 
                                                                  << 9U) 
                                                                 | (vlSelfRef.__Vnontrivs.__VdlySched.awaitingCurrentTime() 
                                                                    << 8U))) 
                                                             | (((((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk)) 
                                                                     & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0)) 
                                                                    << 3U) 
                                                                   | (((::IData)(__Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_he2efe451__0) 
                                                                       != (::IData)(vlSelfRef.__Vtrigprevexpr_he2efe451__1)) 
                                                                      << 2U)) 
                                                                  | ((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk) 
                                                                       & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0))) 
                                                                      << 1U) 
                                                                     | ((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n)) 
                                                                        & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__rst_n__0)))) 
                                                                 << 4U) 
                                                                | (((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk) 
                                                                      & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0))) 
                                                                     << 3U) 
                                                                    | (((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n)) 
                                                                        & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__rst_n__0)) 
                                                                       << 2U)) 
                                                                   | ((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk) 
                                                                        & (~ (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0))) 
                                                                       << 1U) 
                                                                      | ((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n)) 
                                                                         & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__rst_n__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__rst_n__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__rst_n__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__rst_n__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0 
            = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk;
        vlSelfRef.__Vtrigprevexpr_he2efe451__1 = __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_he2efe451__0;
    }
    Vtb_uart_tx___024root___timing_ready(vlSelf);
    Vtb_uart_tx___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_uart_tx___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_uart_tx___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_uart_tx___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_uart_tx___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_uart_tx___024root___eval_inact(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_inact\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__Vnontrivs.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("../tb/tb_uart_tx.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_uart_tx___024root___nba_sequent__TOP__0(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___nba_sequent__TOP__1(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___nba_sequent__TOP__2(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___nba_sequent__TOP__3(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___nba_sequent__TOP__4(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___nba_sequent__TOP__5(Vtb_uart_tx___024root* vlSelf);
void Vtb_uart_tx___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vtb_uart_tx___024root___eval_nba(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_nba\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_uart_tx___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((((3ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__0(vlSelf);
                vlSelfRef.__VtraceActivity[1U] = 1U;
            }
            if ((((0x000000000000000cULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__1(vlSelf);
                vlSelfRef.__VtraceActivity[2U] = 1U;
            }
            if ((((0x0000000000000030ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__2(vlSelf);
                vlSelfRef.__VtraceActivity[3U] = 1U;
            }
            if ((((2ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__3(vlSelf);
            }
            if ((((8ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__4(vlSelf);
            }
            if ((((0x0000000000000020ULL & vlSelfRef.__VnbaTriggered[0U])) != 0ULL)) {
                Vtb_uart_tx___024root___nba_sequent__TOP__5(vlSelf);
            }
        }
        Vtb_uart_tx___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_uart_tx___024root___eval_obs(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_obs\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_uart_tx___024root___eval_react(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_react\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_uart_tx___024root___eval_postponed(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_postponed\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_uart_tx___024root____VbeforeTrig_ha5f3047a__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__0(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("../wf/uart_tx.vcd"s);
    vlSymsp->_traceDumpOpen();
    while ((1U & (~ ((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
                     & ((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
                        & (0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)))))) {
        Vtb_uart_tx___024root____VbeforeTrig_ha5f3047a__0(vlSelf, 
                                                          "@( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))");
        co_await vlSelfRef.__Vnontrivs.__VtrigSched_ha5f3047a__0.trigger(1U, 
                                                                         nullptr, 
                                                                         "@( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))", 
                                                                         "../tb/tb_uart_tx.sv", 
                                                                         38);
    }
    if (VL_UNLIKELY((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail) 
                      | ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail) 
                         | (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail)))))) {
        VL_WRITEF_NX("[%0t] %%Error: tb_uart_tx.sv:40: Assertion failed in %m: FAIL: One or more UART TX configuration failed.\n",3, 'M',vlSymsp->__Vm_topNames[1].c_str(),"", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("../tb/tb_uart_tx.sv", 40, "");
    } else {
        VL_WRITEF_NX("PASS: All UART TX configurations passed.\n",0);
    }
    VL_FINISH_MT("../tb/tb_uart_tx.sv", 43, "");
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1____Vfork_1__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_1__sync);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::IData/*31:0*/ tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i;
    tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i = 0;
    // Body
    tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTS_III(32, 0x00000100U, tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i)) {
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testvec[(0x000000ffU 
                                                           & tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i)] 
            = (0x000000ffU & tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i);
        tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i 
            = ((::IData)(1U) + tb_uart_tx__DOT__cfg11__DOT__unnamedblk1__DOT__i);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt = 0U;
    {
        ::VlForkSync __Vfork_1__sync;
        __Vfork_1__sync.init(2U, nullptr);
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n = 0U;
        __Vfork_1__sync.done("../tb/tb_uart_tx_inst.sv", 
                             36);
        Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1____Vfork_1__1(vlSelf, __Vfork_1__sync);
        co_await __Vfork_1__sync.join(nullptr, "../tb/tb_uart_tx_inst.sv", 
                                      35);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid = 0U;
    co_return;
}

void Vtb_uart_tx___024root____VbeforeTrig_h89380570__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1____Vfork_1__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_1__sync) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__1____Vfork_1__1\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_uart_tx___024root____VbeforeTrig_h89380570__0(vlSelf, 
                                                      "@(negedge tb_uart_tx.cfg11.tx_clk)");
    co_await vlSelfRef.__Vnontrivs.__VtrigSched_h89380570__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_uart_tx.cfg11.tx_clk)", 
                                                                     "../tb/tb_uart_tx_inst.sv", 
                                                                     37);
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n = 1U;
    __Vfork_1__sync.done("../tb/tb_uart_tx_inst.sv", 
                         37);
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__2(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk = 0U;
    do {
        co_await vlSelfRef.__Vnontrivs.__VdlySched.delay(0x00000000000003e8ULL, 
                                                         nullptr, 
                                                         "../tb/tb_uart_tx_inst.sv", 
                                                         45);
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk 
            = (1U & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk)));
    } while (((0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail))));
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3____Vfork_2__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_2__sync);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::IData/*31:0*/ tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i;
    tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i = 0;
    // Body
    tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTS_III(32, 0x00000100U, tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i)) {
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testvec[(0x000000ffU 
                                                           & tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i)] 
            = (0x000000ffU & tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i);
        tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i 
            = ((::IData)(1U) + tb_uart_tx__DOT__cfg10__DOT__unnamedblk1__DOT__i);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt = 0U;
    {
        ::VlForkSync __Vfork_2__sync;
        __Vfork_2__sync.init(2U, nullptr);
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n = 0U;
        __Vfork_2__sync.done("../tb/tb_uart_tx_inst.sv", 
                             36);
        Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3____Vfork_2__1(vlSelf, __Vfork_2__sync);
        co_await __Vfork_2__sync.join(nullptr, "../tb/tb_uart_tx_inst.sv", 
                                      35);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid = 0U;
    co_return;
}

void Vtb_uart_tx___024root____VbeforeTrig_hdba341f3__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3____Vfork_2__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_2__sync) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__3____Vfork_2__1\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_uart_tx___024root____VbeforeTrig_hdba341f3__0(vlSelf, 
                                                      "@(negedge tb_uart_tx.cfg10.tx_clk)");
    co_await vlSelfRef.__Vnontrivs.__VtrigSched_hdba341f3__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_uart_tx.cfg10.tx_clk)", 
                                                                     "../tb/tb_uart_tx_inst.sv", 
                                                                     37);
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n = 1U;
    __Vfork_2__sync.done("../tb/tb_uart_tx_inst.sv", 
                         37);
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__4(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__4\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk = 0U;
    do {
        co_await vlSelfRef.__Vnontrivs.__VdlySched.delay(0x00000000000003e8ULL, 
                                                         nullptr, 
                                                         "../tb/tb_uart_tx_inst.sv", 
                                                         45);
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk 
            = (1U & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk)));
    } while (((0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail))));
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5____Vfork_3__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_3__sync);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::IData/*31:0*/ tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i;
    tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i = 0;
    // Body
    tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTS_III(32, 0x00000100U, tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i)) {
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testvec[(0x000000ffU 
                                                           & tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i)] 
            = (0x000000ffU & tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i);
        tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i 
            = ((::IData)(1U) + tb_uart_tx__DOT__cfg00__DOT__unnamedblk1__DOT__i);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt = 0U;
    {
        ::VlForkSync __Vfork_3__sync;
        __Vfork_3__sync.init(2U, nullptr);
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n = 0U;
        __Vfork_3__sync.done("../tb/tb_uart_tx_inst.sv", 
                             36);
        Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5____Vfork_3__1(vlSelf, __Vfork_3__sync);
        co_await __Vfork_3__sync.join(nullptr, "../tb/tb_uart_tx_inst.sv", 
                                      35);
    }
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid = 0U;
    co_return;
}

void Vtb_uart_tx___024root____VbeforeTrig_h657aa9dc__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5____Vfork_3__1(Vtb_uart_tx___024root* vlSelf, ::VlForkSync __Vfork_3__sync) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__5____Vfork_3__1\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_uart_tx___024root____VbeforeTrig_h657aa9dc__0(vlSelf, 
                                                      "@(negedge tb_uart_tx.cfg00.tx_clk)");
    co_await vlSelfRef.__Vnontrivs.__VtrigSched_h657aa9dc__0.trigger(0U, 
                                                                     nullptr, 
                                                                     "@(negedge tb_uart_tx.cfg00.tx_clk)", 
                                                                     "../tb/tb_uart_tx_inst.sv", 
                                                                     37);
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n = 1U;
    __Vfork_3__sync.done("../tb/tb_uart_tx_inst.sv", 
                         37);
    co_return;
}

VlCoroutine Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__6(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_initial__TOP__Vtiming__6\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk = 0U;
    do {
        co_await vlSelfRef.__Vnontrivs.__VdlySched.delay(0x00000000000003e8ULL, 
                                                         nullptr, 
                                                         "../tb/tb_uart_tx_inst.sv", 
                                                         45);
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk 
            = (1U & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk)));
    } while (((0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail))));
    co_return;
}

bool Vtb_uart_tx___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___trigger_anySet__ico\n"); );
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

bool Vtb_uart_tx___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___trigger_anySet__act\n"); );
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

void Vtb_uart_tx___024root___nba_sequent__TOP__0(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_valid_1;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_valid_1 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_3;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_3 = 0;
    ::IData/*31:0*/ __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4;
    __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 0;
    ::CData/*2:0*/ __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7 = 0;
    // Body
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state;
    __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_valid_1 
        = ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n) 
           && (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready) 
                & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid))) 
               & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt)));
    if (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n) {
        if ((0U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
            if (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid) 
                 & (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready))) {
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7 = 0U;
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 1U;
                vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg 
                    = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_data;
            } else {
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 0U;
            }
        } else {
            if ((1U != vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7 
                        = (7U & ((::IData)(1U) + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt)));
                }
            }
            if ((1U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 2U;
            } else if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                if ((8U <= (0x0000000fU & ((::IData)(1U) 
                                           + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt))))) {
                    __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 3U;
                }
            } else if ((3U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 4U;
            } else if ((4U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 0U;
            }
        }
        if ((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid))) 
             & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt))) {
            __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_3 
                = ((::IData)(1U) + vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt);
            __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4 = 0xffffffffU;
            vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_data 
                = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testvec
                [(0x000000ffU & vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt)];
        }
    } else {
        __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_3 = 0U;
        __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4 = 0xffffffffU;
        __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7 = 0U;
        __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5 = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_data = 0U;
    }
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt 
        = __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt_7;
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state 
        = __Vdly__tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state_5;
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx 
        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)
                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg) 
                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt))
                  : ((3U != vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                     | VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg)))));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt 
        = ((__Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_3 
            & __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4) 
           | (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt 
              & (~ __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4)));
    __Vdly_Mask__tb_uart_tx__DOT__cfg11__DOT__tx_testcnt_4 = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready 
        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state))))) 
                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid 
        = __Vdly__tb_uart_tx__DOT__cfg11__DOT__tx_valid_1;
}

void Vtb_uart_tx___024root___nba_sequent__TOP__1(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__1\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_valid_20;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_valid_20 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_22;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_22 = 0;
    ::IData/*31:0*/ __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23;
    __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 0;
    ::CData/*2:0*/ __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26 = 0;
    // Body
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state;
    __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_valid_20 
        = ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n) 
           && (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready) 
                & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid))) 
               & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt)));
    if (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n) {
        if ((0U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
            if (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid) 
                 & (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready))) {
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26 = 0U;
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 1U;
                vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg 
                    = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_data;
            } else {
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 0U;
            }
        } else {
            if ((1U != vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26 
                        = (7U & ((::IData)(1U) + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt)));
                }
            }
            if ((1U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 2U;
            } else if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                if ((8U <= (0x0000000fU & ((::IData)(1U) 
                                           + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt))))) {
                    __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 3U;
                }
            } else if ((3U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 4U;
            } else if ((4U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 0U;
            }
        }
        if ((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid))) 
             & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt))) {
            __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_22 
                = ((::IData)(1U) + vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt);
            __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23 = 0xffffffffU;
            vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_data 
                = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testvec
                [(0x000000ffU & vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt)];
        }
    } else {
        __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_22 = 0U;
        __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23 = 0xffffffffU;
        __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26 = 0U;
        __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24 = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_data = 0U;
    }
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt 
        = __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt_26;
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state 
        = __Vdly__tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state_24;
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx 
        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)
                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg) 
                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt))
                  : (~ ((3U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                        & VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg))))));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt 
        = ((__Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_22 
            & __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23) 
           | (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt 
              & (~ __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23)));
    __Vdly_Mask__tb_uart_tx__DOT__cfg10__DOT__tx_testcnt_23 = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready 
        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state))))) 
                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid 
        = __Vdly__tb_uart_tx__DOT__cfg10__DOT__tx_valid_20;
}

void Vtb_uart_tx___024root___nba_sequent__TOP__2(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__2\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_valid_39;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_valid_39 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_41;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_41 = 0;
    ::IData/*31:0*/ __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42;
    __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42 = 0;
    ::IData/*31:0*/ __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 0;
    ::CData/*2:0*/ __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45 = 0;
    // Body
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state;
    __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_valid_39 
        = ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n) 
           && (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready) 
                & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid))) 
               & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)));
    if (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n) {
        if ((0U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
            if (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid) 
                 & (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready))) {
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45 = 0U;
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 1U;
                vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg 
                    = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_data;
            } else {
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 0U;
            }
        } else {
            if ((1U != vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45 
                        = (7U & ((::IData)(1U) + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt)));
                }
            }
            if ((1U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 2U;
            } else if ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                if ((8U <= (0x0000000fU & ((::IData)(1U) 
                                           + (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt))))) {
                    __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 4U;
                }
            } else if ((3U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 4U;
            } else if ((4U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)) {
                __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 0U;
            }
        }
        if ((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready) 
              & (~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid))) 
             & (0x00000100U > vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt))) {
            __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_41 
                = ((::IData)(1U) + vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt);
            __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42 = 0xffffffffU;
            vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_data 
                = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testvec
                [(0x000000ffU & vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)];
        }
    } else {
        __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_41 = 0U;
        __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42 = 0xffffffffU;
        __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45 = 0U;
        __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43 = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_data = 0U;
    }
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt 
        = __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt_45;
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state 
        = __Vdly__tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state_43;
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx 
        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)
                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg) 
                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt))
                  : (~ ((3U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                        & VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg))))));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt 
        = ((__Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_41 
            & __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42) 
           | (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt 
              & (~ __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42)));
    __Vdly_Mask__tb_uart_tx__DOT__cfg00__DOT__tx_testcnt_42 = 0U;
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready 
        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state))))) 
                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid 
        = __Vdly__tb_uart_tx__DOT__cfg00__DOT__tx_valid_39;
}

void Vtb_uart_tx___024root___nba_sequent__TOP__3(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__3\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON)) {
        if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_FAIL_ON)) {
            if (VL_UNLIKELY(((((((((((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s2) 
                                       & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0)) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))) 
                                     | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s4) 
                                         & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                            != (1U 
                                                & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1)))) 
                                        & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                           == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                    | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s6) 
                                        & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                           != (1U & 
                                               ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                                >> 1U)))) 
                                       & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                          == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                   | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s8) 
                                       & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                          != (1U & 
                                              ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                               >> 2U)))) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                  | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s10) 
                                      & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                         != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                                   >> 3U)))) 
                                     & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                        == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                 | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s12) 
                                     & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                        != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                                  >> 4U)))) 
                                    & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                       == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s14) 
                                    & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                       != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                                 >> 5U)))) 
                                   & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                               | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s16) 
                                   & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                      != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                                >> 6U)))) 
                                  & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                     == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                              | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s18) 
                                  & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
                                     != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                                               >> 7U)))) 
                                 & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                    == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))))))) {
                vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail = 1U;
                VL_WRITEF_NX("[%0t] %%Error: tb_uart_tx_inst.sv:116: Assertion failed in %m: FAIL: %m configuration transmits incorrectly.\n",3, 'M',vlSymsp->__Vm_topNames[1].c_str(),"cfg11.uart_tx_correct_s", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("../tb/tb_uart_tx_inst.sv", 116, "");
            }
        }
    }
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s18 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s16) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 6U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s16 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s14) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 5U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s14 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s12) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 4U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s12 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s10) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 3U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s10 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s8) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 2U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s8 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s6) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1) 
                         >> 1U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s6 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s4) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0) 
               == (1U & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1)))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s4 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s2) 
            & (~ (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s2 
        = ((vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON) 
            & ((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT___Vpast_1_1)) 
               & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_valid_2))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT___Vpast_1_1 
        = vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_valid_2;
    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill 
        = vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL);
}

void Vtb_uart_tx___024root___nba_sequent__TOP__4(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__4\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON)) {
        if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_FAIL_ON)) {
            if (VL_UNLIKELY(((((((((((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s2) 
                                       & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3)) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))) 
                                     | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s4) 
                                         & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                            != (1U 
                                                & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4)))) 
                                        & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                           == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                    | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s6) 
                                        & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                           != (1U & 
                                               ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                                >> 1U)))) 
                                       & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                          == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                   | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s8) 
                                       & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                          != (1U & 
                                              ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                               >> 2U)))) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                  | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s10) 
                                      & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                         != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                                   >> 3U)))) 
                                     & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                        == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                 | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s12) 
                                     & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                        != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                                  >> 4U)))) 
                                    & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                       == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s14) 
                                    & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                       != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                                 >> 5U)))) 
                                   & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                               | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s16) 
                                   & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                      != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                                >> 6U)))) 
                                  & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                     == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                              | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s18) 
                                  & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
                                     != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                                               >> 7U)))) 
                                 & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                    == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))))))) {
                vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail = 1U;
                VL_WRITEF_NX("[%0t] %%Error: tb_uart_tx_inst.sv:116: Assertion failed in %m: FAIL: %m configuration transmits incorrectly.\n",3, 'M',vlSymsp->__Vm_topNames[1].c_str(),"cfg10.uart_tx_correct_s", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("../tb/tb_uart_tx_inst.sv", 116, "");
            }
        }
    }
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s18 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s16) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 6U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s16 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s14) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 5U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s14 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s12) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 4U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s12 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s10) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 3U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s10 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s8) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 2U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s8 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s6) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4) 
                         >> 1U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s6 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s4) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3) 
               == (1U & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4)))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s4 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s2) 
            & (~ (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s2 
        = ((vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON) 
            & ((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT___Vpast_1_1)) 
               & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_valid_5))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT___Vpast_1_1 
        = vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_valid_5;
    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill 
        = vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL);
}

void Vtb_uart_tx___024root___nba_sequent__TOP__5(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___nba_sequent__TOP__5\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON)) {
        if (vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_FAIL_ON)) {
            if (VL_UNLIKELY(((((((((((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s2) 
                                       & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6)) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))) 
                                     | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s4) 
                                         & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                            != (1U 
                                                & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7)))) 
                                        & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                           == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                    | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s6) 
                                        & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                           != (1U & 
                                               ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                                >> 1U)))) 
                                       & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                          == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                   | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s8) 
                                       & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                          != (1U & 
                                              ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                               >> 2U)))) 
                                      & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                         == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                  | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s10) 
                                      & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                         != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                                   >> 3U)))) 
                                     & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                        == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                 | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s12) 
                                     & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                        != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                                  >> 4U)))) 
                                    & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                       == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                                | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s14) 
                                    & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                       != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                                 >> 5U)))) 
                                   & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                               | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s16) 
                                   & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                      != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                                >> 6U)))) 
                                  & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                     == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)))) 
                              | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s18) 
                                  & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
                                     != (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                                               >> 7U)))) 
                                 & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                    == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL))))))) {
                vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail = 1U;
                VL_WRITEF_NX("[%0t] %%Error: tb_uart_tx_inst.sv:116: Assertion failed in %m: FAIL: %m configuration transmits incorrectly.\n",3, 'M',vlSymsp->__Vm_topNames[1].c_str(),"cfg00.uart_tx_correct_s", 'T',-9
                             , '#',64,VL_TIME_UNITED_Q(1000));
                VL_STOP_MT("../tb/tb_uart_tx_inst.sv", 116, "");
            }
        }
    }
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s18 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s16) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 6U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s16 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s14) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 5U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s14 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s12) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 4U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s12 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s10) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 3U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s10 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s8) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 2U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s8 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s6) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7) 
                         >> 1U)))) & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
                                      == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s6 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s4) 
            & ((::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6) 
               == (1U & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7)))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s4 
        = (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s2) 
            & (~ (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s2 
        = ((vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_ON) 
            & ((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT___Vpast_1_1)) 
               & (::IData)(vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_valid_8))) 
           & (vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
              == vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL)));
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT___Vpast_1_1 
        = vlSelfRef.__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_valid_8;
    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill 
        = vlSymsp->_vm_contextp__->assertCtlGet<1, 1>(VerilatedAssertCtlQuery::ASSERT_CTL_KILL);
}

void Vtb_uart_tx___024root___timing_ready(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___timing_ready\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((((0x0000000000000040ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_ha5f3047a__0.ready(
                                                              "@( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))");
    }
    if ((((0x0000000000000080ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h89380570__0.ready(
                                                              "@(negedge tb_uart_tx.cfg11.tx_clk)");
    }
    if ((((0x0000000000000200ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_hdba341f3__0.ready(
                                                              "@(negedge tb_uart_tx.cfg10.tx_clk)");
    }
    if ((((0x0000000000000400ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h657aa9dc__0.ready(
                                                              "@(negedge tb_uart_tx.cfg00.tx_clk)");
    }
}

void Vtb_uart_tx___024root___timing_resume(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___timing_resume\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vnontrivs.__VtrigSched_ha5f3047a__0.moveToResumeQueue(
                                                                      "@( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))");
    vlSelfRef.__Vnontrivs.__VtrigSched_h89380570__0.moveToResumeQueue(
                                                                      "@(negedge tb_uart_tx.cfg11.tx_clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_hdba341f3__0.moveToResumeQueue(
                                                                      "@(negedge tb_uart_tx.cfg10.tx_clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_h657aa9dc__0.moveToResumeQueue(
                                                                      "@(negedge tb_uart_tx.cfg00.tx_clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_ha5f3047a__0.resume(
                                                           "@( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))");
    vlSelfRef.__Vnontrivs.__VtrigSched_h89380570__0.resume(
                                                           "@(negedge tb_uart_tx.cfg11.tx_clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_hdba341f3__0.resume(
                                                           "@(negedge tb_uart_tx.cfg10.tx_clk)");
    vlSelfRef.__Vnontrivs.__VtrigSched_h657aa9dc__0.resume(
                                                           "@(negedge tb_uart_tx.cfg00.tx_clk)");
    if ((((0x0000000000000100ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
        vlSelfRef.__Vnontrivs.__VdlySched.resume();
    }
}

void Vtb_uart_tx___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_uart_tx___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_uart_tx___024root____VbeforeTrig_ha5f3047a__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root____VbeforeTrig_ha5f3047a__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    ::CData/*0:0*/ __Vtrigprevexpr_he2efe451__0;
    __Vtrigprevexpr_he2efe451__0 = 0;
    // Body
    __Vtrigprevexpr_he2efe451__0 = ((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
                                    & ((0x00000100U 
                                        <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
                                       & (0x00000100U 
                                          <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)));
    __VTmp[0U] = (::QData)((::IData)((((::IData)(__Vtrigprevexpr_he2efe451__0) 
                                       != (::IData)(vlSelfRef.__Vtrigprevexpr_he2efe451__1)) 
                                      << 6U)));
    vlSelfRef.__Vtrigprevexpr_he2efe451__1 = __Vtrigprevexpr_he2efe451__0;
    if ((0x0000000000000040ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_ha5f3047a__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_uart_tx___024root____VbeforeTrig_h89380570__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root____VbeforeTrig_h89380570__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (::QData)((::IData)((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk)) 
                                       & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0)) 
                                      << 7U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk;
    if ((0x0000000000000080ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h89380570__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_uart_tx___024root____VbeforeTrig_hdba341f3__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root____VbeforeTrig_hdba341f3__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (::QData)((::IData)((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk)) 
                                       & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0)) 
                                      << 9U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk;
    if ((0x0000000000000200ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_hdba341f3__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_uart_tx___024root____VbeforeTrig_h657aa9dc__0(Vtb_uart_tx___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root____VbeforeTrig_h657aa9dc__0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::VlUnpacked<::QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (::QData)((::IData)((((~ (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk)) 
                                       & (::IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0)) 
                                      << 0x0000000aU)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk;
    if ((0x0000000000000400ULL & __VTmp[0U])) {
        vlSelfRef.__Vnontrivs.__VtrigSched_h657aa9dc__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_uart_tx___024root___eval_debug_assertions(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_debug_assertions\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
