#include "jit_env.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/InitLLVM.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/Error.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/ExecutionEngine/Orc/RTDyldObjectLinkingLayer.h"
#include "llvm/ExecutionEngine/Orc/IRTransformLayer.h"
#include "llvm/ExecutionEngine/Orc/ExecutionUtils.h"


using namespace llvm;
namespace{
llvm::orc::JITDylib& createAndInitMainJD(
  llvm::orc::ExecutionSession &exec_session,
  const llvm::DataLayout& data_layout) 
{
  auto &jit_dyn_lib = exec_session.createBareJITDylib("<main>");
  jit_dyn_lib.addGenerator(llvm::cantFail(
      llvm::orc::DynamicLibrarySearchGenerator::GetForCurrentProcess(
          data_layout.getGlobalPrefix())));
  return jit_dyn_lib;
}
}

jit_env::jit_env(
      std::unique_ptr<llvm::orc::ExecutionSession>       ExeS,
      llvm::orc::JITTargetMachineBuilder                 JTMB) 
  : 
    exec_session(std::move(ExeS)), 
    engine(*exec_session, JTMB),
    mangler(*exec_session, llvm::cantFail(JTMB.getDefaultDataLayoutForTarget())),
    dynamic_lib(createAndInitMainJD(*exec_session, llvm::cantFail(JTMB.getDefaultDataLayoutForTarget()))){}


jit_env::~jit_env() 
{
  if (auto err = exec_session->endSession()) exec_session->reportError(std::move(err));
}

llvm::orc::JITDylib& jit_env::getMainJITDylib() 
{
  return dynamic_lib;
}

llvm::Error jit_env::addIRModule(llvm::orc::ThreadSafeModule ts_module) 
{
  return engine.ir_input()->add(dynamic_lib.getDefaultResourceTracker(), std::move(ts_module));
}

llvm::Expected<llvm::orc::ExecutorSymbolDef> jit_env::lookup(std::string_view name) 
{
  return exec_session->lookup({&dynamic_lib}, mangler(name));
}
