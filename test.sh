#!/bin/sh
# SPDX-FileCopyrightText: 2026 Takumi Tani
# SPDX-License-Identifier: MIT
cd "$(dirname "$0")" || exit 1
gcc -std=c99 -Wall -Wextra -Werror -pedantic warikan.c -o warikan || exit 1
fail=0

check() {
    actual=$(printf "$2" | ./warikan 2>/dev/null)
    status=$?
    expected=$(printf "$3")
    if [ "$actual" = "$expected" ] && [ "$status" -eq "$4" ]; then
        echo "OK   $1"
    else
        echo "FAIL $1 (終了コード $status)"
        echo "$actual"
        fail=1
    fi
}

long=$(printf 'a%.0s' $(seq 63))
many=$(printf 'p%d 0\\n' $(seq 100))

check "基本" 'A 9000\nB 3000\nC 0\n' 'C A 4000\nB A 1000' 0
check "端数" 'A 101\nB 0\n' 'B A 50' 0
check "同額" 'A 100\nB 0\nC 0\n' 'B A 33\nC A 33' 0
check "精算不要" 'A 500\n\nB 500' '' 0
check "1人だけ" 'A 500\n' '' 0
check "CRLF改行" 'A 100\r\nB 0\r\n' 'B A 50' 0
check "日本語の名前" '田中 200\n鈴木 0\n' '鈴木 田中 100' 0
check "名前が63バイト" "$long 5\n" '' 0
check "名前が長すぎる" "${long}a 5\n" '' 1
check "空白の抜け" "${long}5\n" '' 1
check "名前の重複" 'A 100\nA 0\n' '' 1
check "100人" "$many" '' 0
check "101人" "$many\nq 0\n" '' 1
check "上限の金額" 'A 1000000000\n' '' 0
check "金額が大きすぎる" 'A 1000000001\n' '' 1
check "数字でない" 'A abc\n' '' 1
check "小数" 'A 1.5\n' '' 1
check "負の値" 'A -1\n' '' 1
check "項目が多い" 'A 1 2\n' '' 1
check "入力なし" '' '' 1

exit $fail
