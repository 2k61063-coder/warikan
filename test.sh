#!/bin/sh
# warikan のテスト。1件でも失敗すれば終了コード1
cd "$(dirname "$0")" || exit 1
gcc -std=c99 -Wall -Wextra -Werror -pedantic warikan.c -o warikan || exit 1
fail=0

# check テスト名 入力 期待する出力 期待する終了コード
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

check "基本" 'A 9000\nB 3000\nC 0\n' \
      '合計 12000円 / 3人 (1人あたり 4000円)\nC → A 4000円\nB → A 1000円' 0
check "端数" 'A 101\nB 0\n' \
      '合計 101円 / 2人 (1人あたり 50円、1人は1円多く負担)\nB → A 50円' 0
check "精算不要" 'A 500\n\nB 500' \
      '合計 1000円 / 2人 (1人あたり 500円)' 0
check "数字でない" 'A abc\n' '' 1
check "負の値" 'A -1\n' '' 1
check "項目が多い" 'A 1 2\n' '' 1
check "入力なし" '' '' 1

exit $fail
