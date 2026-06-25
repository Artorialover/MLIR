#include "EleFuseOps.h"
#include "ElementWiseDialect.h"
#include "mlir/IR/OpImplementation.h"

#include "mlir/Support/LLVM.h"

#define GET_OP_CLASSES
#include "EleFuseOps.cpp.inc"


namespace elementwise{

    mlir::LogicalResult AddOp::verify() {
        if (getLhs().getType() != getRhs().getType()) {
            return emitOpError("input operands must have the same type");
        }
        if (getResult().getType() != getLhs().getType()) {
            return emitOpError("result type must match input type");
        }
        return mlir::success();
    }
    mlir::LogicalResult MulOp::verify() {
        if (getLhs().getType() != getRhs().getType()) {
            return emitOpError("input operands must have the same type");
        }
        if (getResult().getType() != getLhs().getType()) {
            return emitOpError("result type must match input type");
        }
        return mlir::success();
    }
    mlir::LogicalResult ReluOp::verify() {
        if (getResult().getType() != getInput().getType()) {
            return emitOpError("result type must match input type");
        }
        return mlir::success();
    }
    mlir::LogicalResult FusedElementwiseOp::verify() {
        if (getBody().empty())
            return emitOpError("must have exactly one region");
        
        auto& block = getBody().front();
        if (block.empty() || !mlir::isa<elementwise::YieldOp>(block.back())) {
            return emitOpError("region must end with 'elementwise.yield'");
        }
        return mlir::success();
    }
}

