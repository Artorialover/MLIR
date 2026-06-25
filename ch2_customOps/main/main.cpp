#include "mlir/ExecutionEngine/ExecutionEngine.h"
#include "mlir/ExecutionEngine/OptUtils.h"
#include "mlir/IR/MLIRContext.h"
#include "mlir/InitAllDialects.h"
#include "mlir/InitAllPasses.h"
#include "mlir/Parser/Parser.h"
#include "mlir/Pass/PassManager.h"
#include "mlir/Support/FileUtilities.h"
#include "mlir/Target/LLVMIR/Dialect/Builtin/BuiltinToLLVMIRTranslation.h"
#include "mlir/Target/LLVMIR/Dialect/LLVMIR/LLVMToLLVMIRTranslation.h"
#include "mlir/Target/LLVMIR/Export.h"
#include "mlir/Target/LLVMIR/Dialect/LLVMIR/LLVMToLLVMIRTranslation.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Target/LLVMIR/Export.h"

#include "llvm/Support/raw_ostream.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ExecutionEngine/Orc/JITTargetMachineBuilder.h"
#include "llvm/ExecutionEngine/Orc/LLJIT.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/Error.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/TargetSelect.h"

#include "mlir/Dialect/Math/IR/Math.h"
// NOTE project headers
#include "ElementWiseDialect.h"
#include "EleFuseOps.h"


int main(int argc, char **argv) {

  llvm::outs() << "[INFO] Start MLIR context...\n";

  mlir::registerMLIRContextCLOptions();
  mlir::registerPassManagerCLOptions();

  // cl::ParseCommandLineOptions(argc, argv, "elementwise fused compiler\n");
  mlir::MLIRContext context;

// NOTE MLIR context load custom dialect 
  context.loadDialect<mlir::arith::ArithDialect>();
  context.loadDialect<mlir::func::FuncDialect>();
  context.loadDialect<mlir::math::MathDialect>();
  context.loadDialect<mlir::memref::MemRefDialect>();
  context.loadDialect<mlir::LLVM::LLVMDialect>();
  context.loadDialect<mlir::linalg::LinalgDialect>();

  context.getOrLoadDialect<elementwise::ElementWiseDialect>();


   // // 创建 Builder、模块、位置
  mlir::OpBuilder builder(&context);
  auto loc = builder.getUnknownLoc();
  auto module = builder.create<mlir::ModuleOp>(loc);
  builder.setInsertionPointToStart(module.getBody());

  // // 1. 构造两个 i32 常量
  mlir::Value v1 = builder.create<mlir::arith::ConstantOp>(loc, builder.getI32IntegerAttr(10));
  mlir::Value v2 = builder.create<mlir::arith::ConstantOp>(loc, builder.getI32IntegerAttr(20));

  // // 2. 构造自定义算子 demo.add
  llvm::outs() << "[INFO] Creating demo.add op...\n";
  builder.create<elementwise::AddOp>(loc, builder.getI32Type(),v1, v2);

  // // 3. 打印最终 MLIR 文本 IR
  llvm::outs() << "\n===== Generated MLIR =====\n";
  module.print(llvm::outs());

  return 0;
}
