#include "mlir/IR/MLIRContext.h"
#include "DemoDialect/DemoDialect.h"
#include "llvm/Support/raw_ostream.h"

int main() {
  llvm::outs() << "[INFO] Start MLIR context...\n";

  mlir::MLIRContext ctx;
  // 加载自定义 Dialect（会触发构造函数打印）
  ctx.loadDialect<mlir::demo::DemoDialect>();

  llvm::outs() << "[INFO] All done.\n";
  return 0;
}