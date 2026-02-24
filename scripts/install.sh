#!/bin/bash
# Biên dịch và cài đặt Jirai Compiler

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"

echo "=== BƯỚC 1: BIÊN DỊCH ==="
bash "$SCRIPT_DIR/compile.sh"
if [ $? -ne 0 ]; then
    echo "❌ Cài đặt thất bại ở bước biên dịch."
    exit 1
fi

echo ""
echo "=== BƯỚC 2: CÀI ĐẶT VÀO HỆ THỐNG ==="
bash "$SCRIPT_DIR/copy_to_path.sh"
if [ $? -eq 0 ]; then
    echo ""
    echo "🎉 Cài đặt JIRAI COMPILER HOÀN TẤT THÀNH CÔNG!"
else
    echo "❌ Cài đặt thất bại ở bước sao chép."
    exit 1
fi
