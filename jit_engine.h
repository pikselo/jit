#ifndef JIT_ENGINE_H
#define JIT_ENGINE_H

#include "layer_builder.h" 
#include "llvm/ExecutionEngine/Orc/JITTargetMachineBuilder.h"


// Forward declarations only
namespace llvm {
namespace orc {
  class ExecutionSession;
  class RTDyldObjectLinkingLayer;
  class IRCompileLayer;
  class IRTransformLayer;
} 
} 

class jit_engine{

public:
  jit_engine(
    llvm::orc::ExecutionSession&                       exec_session,
    llvm::orc::JITTargetMachineBuilder                 JTMB);

  ~jit_engine();

    auto ir_input()->std::unique_ptr<llvm::orc::IRTransformLayer>&;

private:
  LayerBuilder                                         layer_builder;
  std::unique_ptr<llvm::orc::RTDyldObjectLinkingLayer> ObjectLinkingLayer;
  std::unique_ptr<llvm::orc::IRCompileLayer>           CompileLayer;
  std::unique_ptr<llvm::orc::IRTransformLayer>         OptIRLayer;
};

#endif