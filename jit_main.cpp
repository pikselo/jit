#include "jit_env.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/InitLLVM.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/Error.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/ExecutionEngine/Orc/IRTransformLayer.h"

using namespace llvm;

namespace{
llvm::Expected<std::unique_ptr<jit_env>> create_jit() 
{
  auto symbol_pool = std::make_shared<llvm::orc::SymbolStringPool>();
  auto exec_proc_control = llvm::orc::SelfExecutorProcessControl::Create(symbol_pool);
  if (not exec_proc_control) return exec_proc_control.takeError();
  llvm::orc::JITTargetMachineBuilder target_machine_builder((*exec_proc_control)->getTargetTriple());

  auto exec_session = std::make_unique<llvm::orc::ExecutionSession>(std::move(*exec_proc_control));

  return std::make_unique<jit_env>(std::move(exec_session), std::move(target_machine_builder));
}

std::unique_ptr<Module> load_module_from_ir(LLVMContext& context) {
  SMDiagnostic err;
  std::unique_ptr<Module> module_to_load = parseIRFile("main.ll", err, context);
  if (not module_to_load.get()) {
    err.print("Jitted execution failed!", errs());
    exit(-1);
  }
  return module_to_load;
}

Error jump_to_jitted_main(std::unique_ptr<Module> M, std::unique_ptr<LLVMContext> context, int argc, char *argv[]) {
  auto JIT = create_jit();
  if (not JIT) return JIT.takeError();

  if (auto Err = JIT.get()->addIRModule(orc::ThreadSafeModule(std::move(M), std::move(context)))) return Err;

  auto MainSym = (*JIT)->lookup("main");
  if (!MainSym) return MainSym.takeError();

  llvm::orc::ExecutorAddr MainExecutorAddr = MainSym->getAddress();
  auto* Main = MainExecutorAddr.toPtr<int(int, char**)>();

  (void)Main(argc, argv);
  return Error::success();
}
}

int main(int argc, char *argv[]) {
  InitLLVM llvm(argc, argv);
  InitializeNativeTarget();
  InitializeNativeTargetAsmPrinter();
  InitializeNativeTargetAsmParser();

  auto context = std::make_unique<LLVMContext>();
  auto loaded_module = load_module_from_ir(*context);

  ExitOnError ExitOnErr("Failed with!: ");
  ExitOnErr(jump_to_jitted_main(std::move(loaded_module), std::move(context), argc, argv));

  return 0;
}