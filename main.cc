// my_file_server/main.cc

#include <memory>
#include <string>
#include <filesystem>

#include "trpc/common/trpc_app.h"
#include "trpc/server/trpc_server.h"
#include "trpc/common/config/trpc_config.h"
#include "trpc/common/trpc_plugin.h"
#include "file_service.h"

using namespace trpc;

int main(int argc, char** argv) {
  // 切换到可执行文件所在目录
  std::filesystem::current_path(std::filesystem::path(argv[0]).parent_path());

  // 初始化配置
  if (TrpcConfig::GetInstance()->Init("./trpc_cpp.yaml") != 0) {
    TRPC_LOG_ERROR("Failed to init config");
    return 1;
  }

  auto server = GetTrpcServer();
  if (!server) {
    TRPC_LOG_ERROR("Failed to get TrpcServer instance");
    return 1;
  }

  // 注册框架插件（包括 codec、filter、metrics 等），确保像 http codec 这样的插件被初始化
  trpc::TrpcPlugin::GetInstance()->RegisterPlugins();

  if (!server->Initialize()) {
    TRPC_LOG_ERROR("Failed to initialize server");
    return 1;
  }

    // 创建 HTTP 服务
  ServicePtr file_service = std::make_shared<my_server::FileServiceImpl>("./storage");

  // 设置服务配置
  ServiceConfig config;
  config.service_name = "file_service";
  config.protocol = "http";
  config.ip = "0.0.0.0";
  config.port = 8088;
  config.network = "tcp";

  // 注册服务
  auto ret = server->RegisterService(config, file_service);
  if (ret != TrpcServer::RegisterRetCode::kOk) {
    TRPC_LOG_ERROR("Failed to register file service: " + std::to_string(static_cast<int>(ret)));
    return 1;
  }  if (!server->Start()) {
    TRPC_LOG_ERROR("Failed to start server");
    return 1;
  }

  server->WaitForShutdown();
  server->Destroy();
  return 0;
}
