// my_file_server/file_service.h

#pragma once

#include <string>

#include "trpc/server/http_service.h"
#include "trpc/server/server_context.h"
#include "trpc/util/log/logging.h"
#include "trpc/util/http/request.h"
#include "trpc/util/http/response.h"
#include "trpc/util/http/routes.h"
#include "trpc/util/http/status.h"
#include "trpc/util/http/http_handler.h"
#include "trpc/util/http/method.h"

namespace my_server {

// 定义文件上传处理器
class FileUploadHandler : public trpc::http::HttpHandler {
 public:
  explicit FileUploadHandler(std::string storage_path) : storage_path_(std::move(storage_path)) {}

  trpc::Status Handle(const trpc::ServerContextPtr& ctx,
                    const trpc::http::RequestPtr& req,
                    trpc::http::Response* rsp) override;
 private:
  std::string storage_path_;
};

// 定义文件下载处理器
class FileDownloadHandler : public trpc::http::HttpHandler {
 public:
  explicit FileDownloadHandler(std::string storage_path) : storage_path_(std::move(storage_path)) {}

  trpc::Status Handle(const trpc::ServerContextPtr& ctx,
                    const trpc::http::RequestPtr& req,
                    trpc::http::Response* rsp) override;
 private:
  std::string storage_path_;
};

// 文件服务实现
class FileServiceImpl : public trpc::HttpService {
 public:
  explicit FileServiceImpl(std::string storage_path);

 private:
  std::string storage_path_;
};

}  // namespace my_server
