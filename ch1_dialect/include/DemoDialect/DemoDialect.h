#ifndef MLIR_DEMO_DIALECT_H
#define MLIR_DEMO_DIALECT_H

#include "mlir/IR/Dialect.h"

// 引入 tblgen 生成代码（后续自动生成）
#include "DemoDialect/DemoOps.h.inc"

namespace mlir {
namespace demo {

class DemoDialect : public Dialect {
public:
  explicit DemoDialect(MLIRContext *context);
  static StringRef getDialectNamespace() { return "demo"; }
};

} // namespace demo
} // namespace mlir

#endif