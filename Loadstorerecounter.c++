
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {

struct LoadStoreCounterPass : public PassInfoMixin<LoadStoreCounterPass> {
  PreservedAnalyses run(Module &M, ModuleAnalysisManager &) {
    unsigned ModuleLoads = 0;
    unsigned ModuleStores = 0;

    errs() << "=== Load/Store Counter: module '" << M.getName() << "' ===\n";

    for (Function &F : M) {
      if (F.isDeclaration())
        continue;

      unsigned Loads = 0;
      unsigned Stores = 0;

      for (Instruction &I : instructions(F)) {
        if (isa<LoadInst>(I))
          ++Loads;
        else if (isa<StoreInst>(I))
          ++Stores;
      }

      ModuleLoads += Loads;
      ModuleStores += Stores;

      errs() << "  function '" << F.getName() << "': "
             << Loads << " load(s), "
             << Stores << " store(s), "
             << (Loads + Stores) << " total memory instruction(s)\n";
    }

    errs() << "=== Module totals: " << ModuleLoads << " load(s), "
           << ModuleStores << " store(s), "
           << (ModuleLoads + ModuleStores) << " total ===\n";

    return PreservedAnalyses::all();
  }
};

} 
PassPluginLibraryInfo getLoadStoreCounterPluginInfo() {
  return {LLVM_PLUGIN_API_VERSION, "LoadStoreCounter", LLVM_VERSION_STRING,
          [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name, ModulePassManager &MPM,
                   ArrayRef<PassBuilder::PipelineElement>) {
                  if (Name == "load-store-counter") {
                    MPM.addPass(LoadStoreCounterPass());
                    return true;
                  }
                  return false;
                });
          }};
}

extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo() {
  return getLoadStoreCounterPluginInfo();
}