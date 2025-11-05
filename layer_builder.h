#ifndef LAYER_BUILDER_H
#define LAYER_BUILDER_H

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

// Forward declarations only
namespace llvm {
namespace orc {
  class ExecutionSession;
  class RTDyldObjectLinkingLayer;
  class IRCompileLayer;
  class IRTransformLayer;
} 
} 

class LayerBuilder {
public:
  LayerBuilder(
    llvm::orc::ExecutionSession &es,
    llvm::orc::JITTargetMachineBuilder& jtmb
  ) : ES(es), JTMB(jtmb) {}

  std::unique_ptr<llvm::orc::RTDyldObjectLinkingLayer> buildObjectLinkingLayer();
  std::unique_ptr<llvm::orc::IRCompileLayer>           buildCompileLayer(llvm::orc::RTDyldObjectLinkingLayer& objLayer);
  std::unique_ptr<llvm::orc::IRTransformLayer>         buildOptIRLayer(llvm::orc::IRCompileLayer &compileLayer);

private:
  llvm::orc::ExecutionSession& ES;
  llvm::orc::JITTargetMachineBuilder& JTMB;
};

#endif