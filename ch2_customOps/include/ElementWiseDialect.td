#ifndef ELEMENTWISE_DIALECT
#define ELEMENTWISE_DIALECT

include "mlir/IR/OpBase.td"

//===----------------------------------------------------------------------===//
// ElementWise dialect definition.
//===----------------------------------------------------------------------===//

def ElementWise_Dialect : Dialect {
    let name = "elementwise";
    let summary = "A elementwise out-of-tree MLIR dialect.";
    let description = [{
        This dialect is minimal example to implement elementwise kind of sample code
        for MLIR.
    }];
    let cppNamespace = "::elementwise";
    // let hasConstantMaterializer = 1;
}

//===----------------------------------------------------------------------===//
// Base elementwise operation definition.
//===----------------------------------------------------------------------===//

class ElementWise_Op<string mnemonic, list<Trait> traits = []> :
        Op<ElementWise_Dialect, mnemonic, traits>;

#endif 
