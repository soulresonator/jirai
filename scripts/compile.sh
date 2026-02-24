#!/bin/bash
# Biên dịch mã nguồn jirai.c thành file thực thi 'jirai' bằng CMake

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"

echo "Đang cấu hình CMake..."
cd "$ROOT_DIR"
mkdir -p build
cd build

cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo "❌ Lỗi cấu hình CMake!"
    exit 1
fi

echo "Đang biên dịch Jirai Compiler..."
cmake --build .

if [ $? -eq 0 ]; then
    echo "✅ Biên dịch thành công! File thực thi nằm tại: $ROOT_DIR/build/jirai"
else
    echo "❌ Lỗi biên dịch!"
    exit 1
fi

