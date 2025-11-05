#include "jit_engine.h" 

#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/ExecutionEngine/JITSymbol.h"
#include "llvm/ExecutionEngine/Orc/CompileUtils.h"
#include "llvm/ExecutionEngine/Orc/ExecutionUtils.h"
#include "llvm/ExecutionEngine/Orc/Mangling.h"
#include "llvm/ExecutionEngine/Orc/ExecutorProcessControl.h"
#include "llvm/ExecutionEngine/SectionMemoryManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/ExecutionEngine/Orc/IRCompileLayer.h"
#include "llvm/ExecutionEngine/Orc/RTDyldObjectLinkingLayer.h"
#include "llvm/ExecutionEngine/Orc/IRTransformLayer.h"


using namespace llvm;

jit_engine::jit_engine(
    llvm::orc::ExecutionSession&                       exec_session,
    llvm::orc::JITTargetMachineBuilder                 JTMB)
  : 
    layer_builder(exec_session, JTMB),
    ObjectLinkingLayer(std::move(layer_builder.buildObjectLinkingLayer())),
    CompileLayer(      std::move(layer_builder.buildCompileLayer(*ObjectLinkingLayer))),
    OptIRLayer(        std::move(layer_builder.buildOptIRLayer(*CompileLayer)))
    {}

jit_engine::~jit_engine() = default;

auto jit_engine::ir_input()->std::unique_ptr<llvm::orc::IRTransformLayer>&{ return OptIRLayer;}