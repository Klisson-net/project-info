set -eu
export PATH=/tmp/rel11/bin:$PATH
base=http://127.0.0.1:8765
curl -sS -L -O "$base/c23-compat-0.1.0.tgz" -O "$base/c23-compat-0.1.0.manifest.json" -O "$base/SHA256SUMS"
sha256sum -c SHA256SUMS
tar -xzf c23-compat-0.1.0.tgz --strip-components=2 package/dist
ls
# step 2 (npm pack already done: yowasp-clang-21.1.4-3.tgz is here)
tar -xzf yowasp-clang-21.1.4-3.tgz --strip-components=2 package/gen/llvm-resources.tar
mkdir -p yowasp wasi-sysroot/include wasi-sysroot/lib
tar -xf llvm-resources.tar -C yowasp
cp -r yowasp/include/wasm32-wasip1 wasi-sysroot/include/
cp -r yowasp/lib/wasm32-wasip1 wasi-sysroot/lib/
# step 3, with the Debian runtime note
clang --target=wasm32-wasip1 --sysroot=wasi-sysroot -std=c23 -pedantic-errors \
  -isystem c23-compat/include main.c c23-compat/lib/libc23compat.a -o main.wasm \
  -nodefaultlibs -lc /usr/lib/llvm-21/lib/clang/21/lib/wasi/libclang_rt.builtins-wasm32.a
wasmtime main.wasm
