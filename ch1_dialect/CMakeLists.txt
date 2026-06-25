cmake_minimum_required(VERSION 3.20)
project(MLIR_DEMO)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==================== 1. 替换为你本地 llvm-project/build 真实路径 ====================
set(MLIR_BUILD_DIR "/home/ubuntu/mlir/llvm-project/build")
set(MLIR_DIR "${MLIR_BUILD_DIR}/lib/cmake/mlir")
set(LLVM_DIR "${MLIR_BUILD_DIR}/lib/cmake/llvm")

# 查找 MLIR & LLVM
find_package(MLIR REQUIRED CONFIG)
find_package(LLVM REQUIRED CONFIG)

# 导入模块
list(APPEND CMAKE_MODULE_PATH "${MLIR_CMAKE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")
include(LLVMConfig)
include(MLIRConfig)
include(TableGen)

# ==================== 2. 关键：对齐 LLVM/MLIR 编译选项（解决 RTTI 报错） ====================
# LLVM/MLIR 默认关闭 RTTI，工程必须保持一致
add_compile_options(-fno-rtti)
# 可选：对齐异常设置（LLVM 常规配置）
add_compile_options(-fno-exceptions)

# 头文件路径
include_directories(
  ${MLIR_INCLUDE_DIRS}
  ${LLVM_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_BINARY_DIR}/include
)

# ==================== 3. 定位 mlir-tblgen 工具 ====================
find_program(MLIR_TBLGEN_EXECUTABLE mlir-tblgen
  PATHS ${MLIR_BUILD_DIR}/bin
  NO_DEFAULT_PATH
  REQUIRED
)

# ==================== 4. TableGen 生成 .inc 文件 ====================
set(DEMO_TD "${CMAKE_SOURCE_DIR}/include/DemoDialect/DemoOps.td")
set(DEMO_OPS_H_INC "${CMAKE_BINARY_DIR}/include/DemoDialect/DemoOps.h.inc")

add_custom_command(
  OUTPUT ${DEMO_OPS_H_INC}
  COMMAND ${MLIR_TBLGEN_EXECUTABLE}
    -gen-op-decls
    -I ${MLIR_BUILD_DIR}/../mlir/include
    -I ${LLVM_BUILD_DIR}/../llvm/include
    -I ${CMAKE_SOURCE_DIR}/include
    ${DEMO_TD}
    -o ${DEMO_OPS_H_INC}
  MAIN_DEPENDENCY ${DEMO_TD}
  COMMENT "Generate DemoOps.h.inc"
)

add_custom_target(DemoOpsGen DEPENDS ${DEMO_OPS_H_INC})

# ==================== 5. Dialect 库（补齐链接库） ====================
add_library(DemoDialect
  lib/DemoDialect/DemoDialect.cpp
)

# 关键：必须链接 MLIRIR + MLIRSupport + LLVMSupport
target_link_libraries(DemoDialect
  PRIVATE
    MLIRIR
    MLIRSupport
    LLVMSupport
)
add_dependencies(DemoDialect DemoOpsGen)

# ==================== 6. 主程序可执行文件 ====================
add_executable(main tools/main.cpp)

# 主程序同样补齐全套依赖
target_link_libraries(main
  PRIVATE
    MLIRIR
    MLIRSupport
    LLVMSupport
    DemoDialect
)