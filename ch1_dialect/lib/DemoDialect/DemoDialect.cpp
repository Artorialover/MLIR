#include "DemoDialect/DemoDialect.h"
#include "llvm/Support/raw_ostream.h"

using namespace mlir;
using namespace mlir::demo;

DemoDialect::DemoDialect(MLIRContext *context)
    : Dialect(getDialectNamespace(), context, TypeID::get<DemoDialect>()) {

  // ===== 打印日志：验证 Dialect 构造/加载成功 =====
  llvm::outs() << "[INFO] DemoDialect loaded successfully!\n";

  // 注册所有 Op（目前暂无，后续补充）
  addOperations<
#define GET_OP_LIST
#include "DemoDialect/DemoOps.h.inc"
#undef GET_OP_LIST
  >();
}