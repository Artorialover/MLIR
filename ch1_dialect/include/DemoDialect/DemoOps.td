include "mlir/IR/OpBase.td"

// 定义自定义 Dialect：名称 demo，IR 中前缀 demo.xxx
def DemoDialect : Dialect {
  let name = "demo";
  let cppNamespace = "::mlir::demo";
  let summary = "Custom Demo Dialect";
}