set -euo pipefail

LLVM_CONFIG="${LLVM_CONFIG:-llvm-config-18}"
CLANG="${CLANG:-clang-18}"
CLANGXX="${CLANGXX:-clang++-18}"
OPT="${OPT:-opt-18}"


command -v "$LLVM_CONFIG" >/dev/null 2>&1 || LLVM_CONFIG=llvm-config
command -v "$CLANG" >/dev/null 2>&1 || CLANG=clang
command -v "$CLANGXX" >/dev/null 2>&1 || CLANGXX=clang++
command -v "$OPT" >/dev/null 2>&1 || OPT=opt

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo ">>> Using: $($CLANG --version | head -n1)"

echo ">>> [1/3] Building LoadStoreCounter.so"
CXXFLAGS="$($LLVM_CONFIG --cxxflags)"
$CLANGXX -shared -fPIC $CXXFLAGS -o LoadStoreCounter.so LoadStoreCounter.cpp

echo ">>> [2/3] Compiling test.c to LLVM IR (test.ll)"
$CLANG -S -emit-llvm -O0 -Xclang -disable-O0-optnone test.c -o test.ll

echo ">>> [3/3] Running the pass on test.ll"
$OPT -load-pass-plugin=./LoadStoreCounter.so \
     -passes=load-store-counter \
     -disable-output \
     test.ll