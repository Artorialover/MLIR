# mlir_tutorial
mlir_tutorial for table gen , pass write , lower to binary , HAL integrate

# How to build
change the LLVM_DIR and MLIR_DIR in CMakeLists.txt first then execute the felowing commands: 

```
mkdir build 
cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..  
```


## Command
```
mkdir build; cd build 
cmake -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..  
```


```

./bin/main-element-wise  ../resources/ele_log.mlir -emit=llvm
./bin/main-element-wise  ../resources/ele_log.mlir -emit=mlir-llvm

// for legalize 
./bin/main-element-wise ../resources/add_mul_legalize_dialect.mlir  -emit=mlir-llvm

```

## for llvm lower and vec func print
```
./tools/llvm_vec_call ../resources/base/llvm_call_base_c_func_printf.mlir
./tools/llvm_vec_call ../resources/base/llvm_call_vec_func_printf.mlir
```

## pass rewrite match 
```
./tools/pass_match_rewrite_struct ../resources/base/pass_rewrite_match.mlir



```

## mem tesnor add , and c func invoke . 
```
./tools/tensor_memref_add_from_ir ../resources/tmp/add_llvm.mlir 
```
