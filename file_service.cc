#include "file_service.h"

#include <filesystem>
#include <fstream>
#include "trpc/util/log/logging.h"
#include "trpc/util/buffer/buffer.h"

namespace my_server {

namespace fs = std::filesystem;

trpc::Status FileUploadHandler::Handle(const trpc::ServerContextPtr& ctx,
                                    const trpc::http::RequestPtr& req,
                                    trpc::http::Response* rsp) {
  if (req->GetMethodType() != trpc::http::MethodType::POST) {
    rsp->SetStatus(trpc::http::kMethodNotAllowed);
    rsp->SetContent("Method not allowed");
    return trpc::kSuccStatus;
  }

  // 记录接收到的上传请求（便于排查远端请求是否到达）
  try {
    std::string client_ip = ctx ? ctx->GetIp() : std::string("unknown");
    uint16_t client_port = ctx ? ctx->GetPort() : 0;
    TRPC_LOG_INFO("Received upload request from " + client_ip + ":" + std::to_string(client_port));
  } catch (...) {
    TRPC_LOG_INFO("Received upload request (client info unavailable)");
  }

  const auto& params = req->GetQueryParameters();
  auto filename = params.Get("filename");
  if (filename.empty()) {
    TRPC_LOG_ERROR("Filename is missing in query parameters.");
    rsp->SetStatus(trpc::http::kBadRequest);
    rsp->SetContent("Filename is required.");
    return trpc::kSuccStatus;
  }

  fs::path dest_path = fs::path(storage_path_) / fs::path(filename).filename();
  TRPC_LOG_INFO("Receiving file to: " + dest_path.string());

  std::ofstream fout(dest_path, std::ios::binary);
  if (!fout.is_open()) {
    TRPC_LOG_ERROR("Failed to open file for writing: " + dest_path.string());
    rsp->SetStatus(trpc::http::kInternalServerError);
    return trpc::kSuccStatus;
  }

  const auto& content = req->GetContent();
  size_t total_bytes = content.size();
  
  TRPC_LOG_INFO("Upload filename=" + filename + ", bytes_received=" + std::to_string(total_bytes));

  if (total_bytes > 0) {
    fout.write(content.data(), total_bytes);
  }

  if (fout.good()) {
    TRPC_LOG_INFO("File upload completed: " + dest_path.string() + ", size: " + std::to_string(total_bytes) + " bytes");
  } else {
    TRPC_LOG_ERROR("File upload failed to write: " + dest_path.string());
    rsp->SetStatus(trpc::http::kInternalServerError);
    return trpc::kSuccStatus;
  }
  
  rsp->SetStatus(trpc::http::kOk);
  rsp->SetContent("File uploaded successfully");
  return trpc::kSuccStatus;
}

trpc::Status FileDownloadHandler::Handle(const trpc::ServerContextPtr& ctx,
                                      const trpc::http::RequestPtr& req,
                                      trpc::http::Response* rsp) {
  if (req->GetMethodType() != trpc::http::MethodType::GET) {
    rsp->SetStatus(trpc::http::kMethodNotAllowed);
    rsp->SetContent("Method not allowed");
    return trpc::kSuccStatus;
  }

  const auto& params = req->GetQueryParameters();
  auto filename = params.Get("filename");
  if (filename.empty()) {
    TRPC_LOG_ERROR("Filename is missing in query parameters.");
    rsp->SetStatus(trpc::http::kBadRequest);
    rsp->SetContent("Filename is required.");
    return trpc::kSuccStatus;
  }

  fs::path src_path = fs::path(storage_path_) / fs::path(filename).filename();

  if (!fs::exists(src_path)) {
    TRPC_LOG_WARN("File not found: " + src_path.string());
    rsp->SetStatus(trpc::http::kNotFound);
    rsp->SetContent("File not found.");
    return trpc::kSuccStatus;
  }

  std::ifstream fin(src_path, std::ios::binary);
  if (!fin.is_open()) {
    TRPC_LOG_ERROR("Failed to open file for reading: " + src_path.string());
    rsp->SetStatus(trpc::http::kInternalServerError);
    return trpc::kSuccStatus;
  }

  size_t file_size = fs::file_size(src_path);
  TRPC_LOG_INFO("Sending file: " + src_path.string() + ", size: " + std::to_string(file_size) + " bytes");

  rsp->SetStatus(trpc::http::kOk);
  rsp->SetHeader("Content-Type", "application/octet-stream");
  rsp->SetHeader("Content-Disposition", "attachment; filename=\"" + filename + "\"");
  rsp->SetHeader("Content-Length", std::to_string(file_size));

  std::vector<char> buffer(1024 * 1024);
  std::string content;
  content.reserve(file_size);

  while (fin) {
    fin.read(buffer.data(), buffer.size());
    std::size_t bytes_read = fin.gcount();
    if (bytes_read > 0) {
      content.append(buffer.data(), bytes_read);
    }
  }

  rsp->SetContent(std::move(content));
  return trpc::kSuccStatus;
}

FileServiceImpl::FileServiceImpl(std::string storage_path) : storage_path_(std::move(storage_path)) {
  fs::create_directories(storage_path_);
  
  // 设置 HTTP 路由
  SetRoutes([this](trpc::http::Routes& r) {
    auto download_handler = std::make_shared<FileDownloadHandler>(storage_path_);
    r.Add(trpc::http::MethodType::GET, trpc::http::Path("/download"), download_handler);
      
    auto upload_handler = std::make_shared<FileUploadHandler>(storage_path_);
    r.Add(trpc::http::MethodType::POST, trpc::http::Path("/upload"), upload_handler);
  });

  TRPC_LOG_INFO("File storage path: " + storage_path_);
}

}  // namespace my_server
