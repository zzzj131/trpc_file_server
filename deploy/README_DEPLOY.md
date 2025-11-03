部署说明（自动脚本）

这个目录包含一个简单的部署脚本和 systemd 单元示例，用来在当前主机上把服务部署到 /opt/file_server 并启用 systemd。

步骤（由脚本完成）：

1. 在仓库根的 `my_file_server` 目录下执行：
   ```bash
   cd /root/workspace/my_file_server
   bash deploy/deploy.sh
   ```

2. 脚本做的事：
   - 将 `build/file_server` 与 `trpc_cpp.yaml` 复制到 `/opt/file_server`
   - 创建 system 用户 `file_srv`，并把目录属主设为该用户
   - 安装 `file_server.service` 到 `/etc/systemd/system/` 并启用启动
   - 尝试在 firewalld/ufw 中打开 8088 端口（若可用）
   - 显示 service status、监听端口和一次本地 curl 测试

3. 手动检查：
   - 服务状态： `sudo systemctl status file_server`
   - 日志流： `sudo journalctl -u file_server -f`
   - 端口监听： `ss -ltnp | grep 8088`

4. 访问：在其他主机上用浏览器或 curl 访问：
   - 上传： `curl -X POST "http://SERVER_IP:8088/upload?filename=test.txt" --data-binary @localfile.txt`
   - 下载： `curl "http://SERVER_IP:8088/download?filename=test.txt" -o downloaded.txt`

注意：
- 脚本需要 sudo 权限来写入 /opt 和 /etc/systemd/system，并控制防火墙与 systemd。
- 若宿主机使用云安全组，请在云控制台中打开 8088/TCP。
- 默认服务以 `file_srv` 用户运行。可在 `deploy/file_server.service` 中修改为其它用户。
