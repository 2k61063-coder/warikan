# warikan

飲み会や旅行の支払いを精算するコマンドです。各自が払った金額を標準入力から読み、全員の負担が同じになる送金方法を標準出力に出します。

## 動作環境

- Ubuntu 24.04
- gcc

## インストール

```
$ sudo apt update
$ sudo apt install -y git gcc
$ git clone git@github.com:2k61063-coder/warikan.git
$ cd warikan
$ gcc -std=c99 -Wall -Wextra warikan.c -o warikan

$ git clone https://github.com/2k61063-coder/warikan        #SSH鍵の設定が済んでいない方はこちらを
```

## 使い方

```
$ printf '田中 9000\n佐藤 3000\n鈴木 0\n' | ./warikan
鈴木 田中 4000
佐藤 田中 1000
```

出力の各行は「払う人 受け取る人 金額(円)」です。精算が不要なときは何も出力しません。

割り切れない端数は、支払額が多い人から順に(同額なら入力順に)1円ずつ多く負担します。

## 入力の形式

- 1行に「名前 支払額」を空白区切りで書きます。空行は無視します。
- 名前は空白を含まない63バイト以内の文字列で、重複できません。
- 支払額は0以上1000000000以下の整数です。
- 人数は1人以上100人以下です。

## テスト

```
$ sh test.sh
```

## ライセンス

- このソフトウェアは[MIT License](LICENSE)で公開しています。
- © 2026 Takumi Tani