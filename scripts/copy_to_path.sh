#!/bin/bash
# Cài đặt file thực thi 'jirai' vào hệ thống qua CMake

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$ROOT_DIR/build"

if [ ! -d "$BUILD_DIR" ] || [ ! -f "$BUILD_DIR/jirai" ]; then
    echo "❌ Không tìm thấy file thực thi 'jirai'. Vui lòng chạy compile.sh trước."
    exit 1
fi

echo "Đang cài đặt 'jirai' vào hệ thống (thường vào /usr/local/bin/, yêu cầu mật khẩu sudo)..."
cd "$BUILD_DIR"
sudo cmake --install .

if [ $? -eq 0 ]; then
    echo "✅ Cài đặt thành công! Bạn có thể chạy lệnh 'jirai' từ bất kỳ đâu."
else
    echo "❌ Lỗi khi cài đặt!"
    exit 1
fi

