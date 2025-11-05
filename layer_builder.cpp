#include "layer_builder.h" 

namespace {

auto module_pass_sequencer(llvm::Module& module_to_run)
{
  llvm::PassBuilder                pass_builder;
  
  llvm::LoopAnalysisManager        loop_analysis;
  llvm::FunctionAnalysisManager    functional_analysis;
  llvm::CGSCCAnalysisManager       cg_analysis;
  llvm::ModuleAnalysisManager      module_analysis;

  functional_analysis.registerPass([&] { return pass_builder.buildDefaultAAPipeline();});
  pass_builder.registerModuleAnalyses(module_analysis);
  pass_builder.registerCGSCCAnalyses(cg_analysis);
  pass_builder.registerFunctionAnalyses(functional_analysis);
  pass_builder.registerLoopAnalyses(loop_analysis);
  pass_builder.crossRegisterProxies(loop_analysis, functional_analysis, cg_analysis, module_analysis);
  llvm::ModulePassManager pass_manager = pass_builder.buildPerModuleDefaultPipeline(llvm::OptimizationLevel::O3);
    
  pass_manager.run(module_to_run, module_analysis);
}

llvm::Expected<llvm::orc::ThreadSafeModule> optimizeModule(
  llvm::orc::ThreadSafeModule ts_module, 
  const llvm::orc::MaterializationResponsibility& R) 
{
  ts_module.withModuleDo(module_pass_sequencer);
  return ts_module;
}
}

std::unique_ptr<llvm::orc::RTDyldObjectLinkingLayer> LayerBuilder::buildObjectLinkingLayer() 
{
  auto GetMemoryManager = []() { return std::make_unique<llvm::SectionMemoryManager>(); };

  auto OL = std::make_unique<llvm::orc::RTDyldObjectLinkingLayer>(ES, GetMemoryManager);

  if (JTMB.getTargetTriple().isOSBinFormatCOFF()) {
    OL->setOverrideObjectFlagsWithResponsibilityFlags(true);
    OL->setAutoClaimResponsibilityForObjectSymbols(true);
  }
  return OL;
}

std::unique_ptr<llvm::orc::IRCompileLayer> LayerBuilder::buildCompileLayer(llvm::orc::RTDyldObjectLinkingLayer& objLayer) 
{
  auto compiler = std::make_unique<llvm::orc::ConcurrentIRCompiler>(JTMB);
  return std::make_unique<llvm::orc::IRCompileLayer>(ES, objLayer, std::move(compiler));
}

std::unique_ptr<llvm::orc::IRTransformLayer> LayerBuilder::buildOptIRLayer(llvm::orc::IRCompileLayer& compileLayer) {
  return std::make_unique<llvm::orc::IRTransformLayer>(ES, compileLayer, optimizeModule);
}

