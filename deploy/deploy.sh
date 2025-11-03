#!/usr/bin/env bash
set -euo pipefail

# Deploy script for my_file_server
# Copies binary and config to /opt/file_server, creates a system user,
# installs systemd unit and starts the service.

INSTALL_DIR=/opt/file_server
SERVICE_NAME=file_server
SERVICE_USER=file_srv
WORKDIR=$(cd "$(dirname "$0")/.." && pwd)
BIN_SRC="$WORKDIR/build/file_server"
CONF_SRC="$WORKDIR/trpc_cpp.yaml"
SERVICE_UNIT_PATH="/etc/systemd/system/${SERVICE_NAME}.service"

echo "Deploying file_server to ${INSTALL_DIR}"

if [ ! -f "$BIN_SRC" ]; then
  echo "Error: binary not found at $BIN_SRC"
  exit 1
fi
if [ ! -f "$CONF_SRC" ]; then
  echo "Warning: config not found at $CONF_SRC. Make sure to provide trpc_cpp.yaml in the install dir."
fi

sudo mkdir -p "$INSTALL_DIR"

# create service user if not exists
if ! id -u "$SERVICE_USER" >/dev/null 2>&1; then
  echo "Creating system user $SERVICE_USER"
  sudo useradd -r -s /sbin/nologin -M "$SERVICE_USER" || true
fi

# copy files
sudo cp -f "$BIN_SRC" "$INSTALL_DIR/"
sudo cp -f "$CONF_SRC" "$INSTALL_DIR/" || true
sudo chown -R "$SERVICE_USER":"$SERVICE_USER" "$INSTALL_DIR"
sudo chmod 0755 "$INSTALL_DIR/$(basename "$BIN_SRC")"

# create storage dir
sudo -u "$SERVICE_USER" mkdir -p "$INSTALL_DIR/storage"

# install systemd unit
if [ -f "$WORKDIR/deploy/${SERVICE_NAME}.service" ]; then
  echo "Installing systemd unit to ${SERVICE_UNIT_PATH}"
  sudo cp "$WORKDIR/deploy/${SERVICE_NAME}.service" "$SERVICE_UNIT_PATH"
else
  echo "No unit file in repository; skipping unit install"
fi

# reload and enable
sudo systemctl daemon-reload
sudo systemctl enable --now "$SERVICE_NAME" || true

# firewall: try firewalld, then ufw, else print instructions
if command -v firewall-cmd >/dev/null 2>&1; then
  echo "Opening port 8088 in firewalld"
  sudo firewall-cmd --permanent --add-port=8088/tcp || true
  sudo firewall-cmd --reload || true
elif command -v ufw >/dev/null 2>&1; then
  echo "Allowing port 8088 in ufw"
  sudo ufw allow 8088/tcp || true
  # don't reload ufw here
else
  echo "No supported firewall tool detected (firewall-cmd/ufw). If your host blocks ports, please open TCP/8088 in your firewall/security group."
fi

# show status
echo "Service status (last 5 lines):"
sudo systemctl status "$SERVICE_NAME" --no-pager -n 5 || true

# check listening
echo "Listening sockets for 8088:"
ss -ltnp | grep :8088 || true

echo "Attempting a local HTTP request to /download (expecting 404 if no file)"
curl -sS -I "http://127.0.0.1:8088/download?filename=__not_exist__" || true

echo "Deployment script finished. If the service is active and listening on 0.0.0.0:8088, other hosts can access http://<this-host-ip>:8088"
