
#ifndef JIT_H
#define JIT_H

#include "llvm/ExecutionEngine/Orc/JITTargetMachineBuilder.h"
#include "llvm/ExecutionEngine/Orc/Mangling.h"
#include "jit_engine.h" 

namespace llvm{
namespace orc{
  class ExecutionSession;
  class JITDylib;
}
}

class jit_env {

private:
  std::unique_ptr<llvm::orc::ExecutionSession>         exec_session;

  jit_engine                                           engine;
  llvm::orc::MangleAndInterner                         mangler;
  llvm::orc::JITDylib&                                 dynamic_lib;

public:
  jit_env(
      std::unique_ptr<llvm::orc::ExecutionSession>       ExeS,
      llvm::orc::JITTargetMachineBuilder                 JTMB);
  
  ~jit_env();
  
  llvm::orc::JITDylib& getMainJITDylib();
  llvm::Error addIRModule(llvm::orc::ThreadSafeModule ts_module);
  llvm::Expected<llvm::orc::ExecutorSymbolDef> lookup(std::string_view name);
};
#endif
