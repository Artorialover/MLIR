#ifndef ELEFUSE_OPS
#define ELEFUSE_OPS

include "ElementWiseDialect.td"
include "mlir/Interfaces/SideEffectInterfaces.td"
include "mlir/Interfaces/InferTypeOpInterface.td"
include "mlir/Interfaces/ControlFlowInterfaces.td"


def EleLogOp : ElementWise_Op<"elelog", [Pure]> {
    let summary = "print elementwise fuse pattern";
    let description = [{
        The "log" operation prints "this is elementwise fuse dialect", and produces
        no results.
    }];
}

def AddOp : ElementWise_Op<"add", [Pure, Elementwise, SameOperandsAndResultType]> {
  let summary = "逐元素加法";
  let description = [{
    对两个张量执行逐元素加法运算，输入和输出张量必须具有相同的类型和形状。
  }];
  
  let arguments = (ins AnyTensor:$lhs, AnyTensor:$rhs);
  let results = (outs AnyTensor:$result);
  
  // 修复装配格式，明确指定结果类型
  let assemblyFormat = "$lhs `,` $rhs attr-dict `:` type($lhs) `->` type($result)";

  let hasVerifier = 1;
}

def MulOp : ElementWise_Op<"mul", [Pure, Elementwise, SameOperandsAndResultType]> {
  let summary = "逐元素乘法";
  let description = [{
    对两个张量执行逐元素乘法运算，输入和输出张量必须具有相同的类型和形状。
  }];
  
  let arguments = (ins AnyTensor:$lhs, AnyTensor:$rhs);
  let results = (outs AnyTensor:$result);
  
  // 明确结果类型的装配格式
  let assemblyFormat = "$lhs `,` $rhs attr-dict `:` type($lhs) `->` type($result)";

  let hasVerifier = 1;
}

def ReluOp : ElementWise_Op<"relu", [Pure, Elementwise, SameOperandsAndResultType]> {
  let summary = "ReLU激活函数";
  let description = [{
    对输入张量执行逐元素ReLU激活运算，输入和输出张量类型必须一致。
  }];
  
  let arguments = (ins AnyTensor:$input);
  let results = (outs AnyTensor:$result);
  
  // 明确结果类型的装配格式
  let assemblyFormat = "$input attr-dict `:` type($input) `->` type($result)";

  let hasVerifier = 1;
}

// 融合操作定义（保持现有定义不变）
def FusedElementwiseOp : ElementWise_Op<"elefused", [Pure]> {
  let summary = "融合的逐元素操作";
  
  let arguments = (ins Variadic<AnyTensor>:$inputs);
  let results = (outs AnyTensor);
  
  let regions = (region AnyRegion:$body);
  
  let assemblyFormat = [{
    `(` $inputs `)` $body attr-dict `:` functional-type($inputs, results)
  }];

  let hasVerifier = 1;
}

def YieldOp : ElementWise_Op<"yield", [Pure, ReturnLike, Terminator]> {
  let summary = "融合操作的结果返回";
  let description = [{
    用于从融合算子的区域中返回结果，必须作为区域的最后一个操作。
  }];
  
  let arguments = (ins AnyTensor:$value);
  let results = (outs);
  
  let assemblyFormat = "$value attr-dict `:` type($value)";
}

#endif // ElementWise_Op from Dialect define
