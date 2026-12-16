#!/bin/bash
# Switches website_ide's c23-compat address between the local test server and the real release.
cd /home/user/website_ide || exit 1
LOCAL=http://127.0.0.1:8765/c23-compat-0.1.0.tgz
REAL=https://github.com/S-L-A-K-E-R/C23_compat/releases/download/v0.1.0/c23-compat-0.1.0.tgz
case "$1" in
  local) sed -i "s#$REAL#$LOCAL#g" pnpm-lock.yaml packages/toolchain/package.json ;;
  real) sed -i "s#$LOCAL#$REAL#g" pnpm-lock.yaml packages/toolchain/package.json ;;
  *) echo "usage: url.sh local|real"; exit 2 ;;
esac
grep -c "$LOCAL" pnpm-lock.yaml packages/toolchain/package.json
