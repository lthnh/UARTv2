// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_baud_rate_gen__pch.h"
#include "verilated_vcd_c.h"

//============================================================
// Constructors

Vtb_baud_rate_gen::Vtb_baud_rate_gen(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vtb_baud_rate_gen{_vcontextp__, _vcname__, true} {}

Vtb_baud_rate_gen::Vtb_baud_rate_gen(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_baud_rate_gen__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
    contextp()->traceBaseModelCbAdd(
        [this](VerilatedTraceBaseC* tfp, int levels, int options) { traceBaseModel(tfp, levels, options); });
}

Vtb_baud_rate_gen::Vtb_baud_rate_gen(const char* _vcname__)
    : Vtb_baud_rate_gen(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_baud_rate_gen::~Vtb_baud_rate_gen() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_baud_rate_gen___024root___eval_debug_assertions(Vtb_baud_rate_gen___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_static(Vtb_baud_rate_gen___024root* vlSelf);
void Vtb_baud_rate_gen___024root___eval_initial(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD bool Vtb_baud_rate_gen___024root___eval_stl(Vtb_baud_rate_gen___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vtb_baud_rate_gen___024root___eval_sample(Vtb_baud_rate_gen___024root* vlSelf);
bool Vtb_baud_rate_gen___024root___eval_ico(Vtb_baud_rate_gen___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vtb_baud_rate_gen___024root___eval_act(Vtb_baud_rate_gen___024root* vlSelf);
bool Vtb_baud_rate_gen___024root___eval_inact(Vtb_baud_rate_gen___024root* vlSelf);
bool Vtb_baud_rate_gen___024root___eval_nba(Vtb_baud_rate_gen___024root* vlSelf);
bool Vtb_baud_rate_gen___024root___eval_obs(Vtb_baud_rate_gen___024root* vlSelf);
bool Vtb_baud_rate_gen___024root___eval_react(Vtb_baud_rate_gen___024root* vlSelf);
void Vtb_baud_rate_gen___024root___eval_postponed(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_final(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__stl(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__ico(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__act(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__nba(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__obs(Vtb_baud_rate_gen___024root* vlSelf);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root___eval_dump_triggers__react(Vtb_baud_rate_gen___024root* vlSelf);

void Vtb_baud_rate_gen::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_baud_rate_gen::eval_step\n"); );
    m_evalLoop.eval();
}

void Vtb_baud_rate_gen::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_baud_rate_gen___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vtb_baud_rate_gen::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
    vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.cleanupForevered();
}

void Vtb_baud_rate_gen::evalStatic() {
    Vtb_baud_rate_gen___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vtb_baud_rate_gen::evalInitial() {
    Vtb_baud_rate_gen___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalStl(bool firstIteration) {
    return Vtb_baud_rate_gen___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vtb_baud_rate_gen::evalSample() {
    Vtb_baud_rate_gen___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalIco(bool firstIteration) {
    return Vtb_baud_rate_gen___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vtb_baud_rate_gen::evalAct() {
    return Vtb_baud_rate_gen___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalInact() {
    return Vtb_baud_rate_gen___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalNba() {
    return Vtb_baud_rate_gen___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalObs() {
    return Vtb_baud_rate_gen___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vtb_baud_rate_gen::evalReact() {
    return Vtb_baud_rate_gen___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vtb_baud_rate_gen::evalPostponed() {
    Vtb_baud_rate_gen___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vtb_baud_rate_gen::evalFinal() {
    Vtb_baud_rate_gen___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersStl() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersIco() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersAct() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersNba() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersObs() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vtb_baud_rate_gen::dumpTriggersReact() {
    Vtb_baud_rate_gen___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

void Vtb_baud_rate_gen::eval_end_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+eval_end_step Vtb_baud_rate_gen::eval_end_step\n"); );
#ifdef VM_TRACE
    // Tracing
    if (VL_UNLIKELY(vlSymsp->__Vm_dumping)) vlSymsp->_traceDump();
#endif  // VM_TRACE
}

//============================================================
// Events and timing
bool Vtb_baud_rate_gen::eventsPending() { return !vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vtb_baud_rate_gen::nextTimeSlot() { return vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_baud_rate_gen::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vtb_baud_rate_gen::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_baud_rate_gen::hierName() const { return vlSymsp->name(); }
const char* Vtb_baud_rate_gen::modelName() const { return "Vtb_baud_rate_gen"; }
unsigned Vtb_baud_rate_gen::threads() const { return 1; }
void Vtb_baud_rate_gen::prepareClone() const { contextp()->prepareClone(); }
void Vtb_baud_rate_gen::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vtb_baud_rate_gen::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false}};
};

//============================================================
// Trace configuration

void Vtb_baud_rate_gen___024root__trace_decl_types(VerilatedVcd* tracep);

void Vtb_baud_rate_gen___024root__trace_init_top(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedVcd* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vtb_baud_rate_gen___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_baud_rate_gen___024root*>(voidSelf);
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(vlSymsp->name(), VerilatedTracePrefixType::SCOPE_MODULE);
    Vtb_baud_rate_gen___024root__trace_decl_types(tracep);
    Vtb_baud_rate_gen___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_register(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD void Vtb_baud_rate_gen::traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options) {
    (void)levels; (void)options;
    VerilatedVcdC* const stfp = dynamic_cast<VerilatedVcdC*>(tfp);
    if (VL_UNLIKELY(!stfp)) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vtb_baud_rate_gen::trace()' called on non-VerilatedVcdC object;"
            " use --trace-fst with VerilatedFst object, and --trace-vcd with VerilatedVcd object");
    }
    stfp->spTrace()->addModel(this);
    stfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->vlInst.TOP), name(), false, 16);
    Vtb_baud_rate_gen___024root__trace_register(&(vlSymsp->vlInst.TOP), stfp->spTrace());
}
