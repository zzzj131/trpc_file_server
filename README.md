# TRPC 文件服务器

这是一个基于 TRPC-CPP 框架实现的简单文件服务器。

## 项目概述

本项目实现了一个基础的文件服务功能，使用 TRPC-CPP 框架构建。支持文件的基本操作服务。

## 环境要求

- C++ 17 或更高版本
- CMake 3.14 或更高版本
- TRPC-CPP 框架
- libcurl 库

## 目录结构

```
.
├── CMakeLists.txt          # CMake 构建配置文件
├── file_service.cc         # 文件服务实现
├── file_service.h          # 文件服务头文件
├── main.cc                 # 主程序入口
├── trpc_cpp.yaml          # TRPC 配置文件
└── deploy/                 # 部署相关文件
    ├── deploy.sh          # 部署脚本
    ├── file_server.service # systemd 服务文件
    └── README_DEPLOY.md    # 部署说明文档
```

## 构建步骤

1. 确保已安装所有必要的依赖项
2. 在项目根目录下创建构建目录：
```bash
mkdir build
cd build
```

3. 执行 CMake 构建：
```bash
cmake ..
make
```

4. 编译完成后，将在 build 目录下生成 `file_server` 可执行文件

## 配置说明

服务配置文件为 `trpc_cpp.yaml`，主要配置项包括：

- app: 应用名称
- server: 服务名称
- bin_path: 可执行文件路径
- conf_path: 配置文件路径
- data_path: 数据文件路径
- log: 日志配置

## 部署

详细的部署说明请参考 `deploy/README_DEPLOY.md`。

## 开发相关

### 依赖管理
项目使用 CMake 进行构建和依赖管理。主要依赖项包括：
- TRPC-CPP 框架
- CURL 库
- 标准 C++ 库

### 开发环境设置
1. 确保 TRPC_ROOT_PATH 环境变量正确设置
2. 配置 protoc 和 trpc_cpp_plugin 路径

