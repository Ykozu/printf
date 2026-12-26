*This project has been created as part of the 42 curriculum by ykozu.*

# ft_printf

## Description

`ft_printf` は、libc の `printf()` を自分で作り直した関数です。静的ライブラリ `libftprintf.a` として使います。

```c
int	ft_printf(const char *format, ...);
```

- `format` の中の普通の文字はそのまま出力し、`%` から始まる変換は、後ろに続く引数を前から順に1つずつ使って出力します。
- 出力した文字数を返します。
- 本家と違い、出力をバッファにためず、1文字ずつ `write()` で出力します。

対応している変換:

| 変換 | 出力 |
| --- | --- |
| `%c` | 1文字 |
| `%s` | 文字列 |
| `%p` | `void *` のアドレスを `0x` 付きの16進数で |
| `%d` / `%i` | 符号付き10進数 |
| `%u` | 符号なし10進数 |
| `%x` / `%X` | 符号なし16進数（小文字 / 大文字） |
| `%%` | `%` |

## Instructions

### ファイル

| ファイル | 内容 |
| --- | --- |
| `ft_printf.c` | `ft_printf()` と、変換ごとに振り分ける `ft_convert()` |
| `ft_putchar.c` | `%c` |
| `ft_putstr.c` | `%s` |
| `ft_putaddress.c` | `%p` と、16進数（小文字）を出す `ft_puthex()` |
| `ft_putnbr.c` | `%d` / `%i` |
| `ft_putunsignedint.c` | `%u` |
| `ft_putsmall16.c` | `%x` |
| `ft_putlarge16.c` | `%X` |
| `ft_putpercent.c` | `%%` |
| `ft_printf.h` | プロトタイプ |

### コンパイル

```sh
make
```

リポジトリのルートに `libftprintf.a` ができます。`cc -Wall -Wextra -Werror` でコンパイルし、`ar rcs` でライブラリにまとめています。`make clean`、`make fclean`、`make re` も使えます。

使うときは、`ft_printf.h` を include してライブラリをリンクします。

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("%s is %d years old\n", "Taro", 20);
	return (0);
}
```

```sh
cc main.c libftprintf.a
```

### テスト用のコンパイル

`ft_printf.c` の一番下にテスト用の `main` を書いた状態で、次のように実行します。

```sh
cc -Wall -Wextra -Werror ft_printf.c ft_put*.c
./a.out
```

### テスト

本家 `printf` と同じ引数で呼び、出力と返り値の両方を比べました。

- 9つの変換それぞれと、全部を1つの書式に混ぜたもの
- `%d`: `0`、`-42`、`INT_MAX`、`INT_MIN`
- `%u`: `0`、`UINT_MAX`、`-1`
- `%x` / `%X`: `0`、`255`、`UINT_MAX`
- `%s` に `NULL` と空文字、`%p` に `NULL`、`%c` に `'\0'`
- 変換のない文字列、空の文字列

### 仕組み

`format` をインデックスで1文字ずつ見ていきます。

1. **普通の文字**: `ft_putchar` でそのまま出力する。
2. **`%` が来たら**: 次の文字（変換指定子）を、`va_list` のポインタと一緒に `ft_convert` に渡す。
3. **ft_convert**: 変換指定子に合った型で `va_arg` を使って次の引数を取り出し、変換ごとの関数で出力する。

どの関数も出力した文字数を返すので、それを `total_len` に足していき、最後に返します。

例: `ft_printf("%s is %d", "Taro", 20)`

| 見ている文字 | すること | 出力 | total_len |
| --- | --- | --- | --- |
| `%s` | `va_arg(ap, char *)` で `"Taro"` を取り出して出力 | `Taro` | 4 |
| ` is ` | 1文字ずつそのまま出力 | ` is ` | 8 |
| `%d` | `va_arg(ap, int)` で `20` を取り出して出力 | `20` | 10 |
| `\0` | ループ終了 | | 10 を返す |

`va_arg` で取り出すときの型:

| 変換 | 型 |
| --- | --- |
| `%c`, `%d`, `%i` | `int`（`char` は `...` に渡すと `int` に変換されるため） |
| `%u`, `%x`, `%X` | `unsigned int` |
| `%s` | `char *` |
| `%p` | `void *`（出力するときに `unsigned long` に変換） |

### この方法を選んだ理由

- **役割を分ける。** ループは「`%` かどうか」だけ、`ft_convert` は「どの変換か」だけ、`ft_put*` は「出力する」だけを担当します。新しい変換を足すときは、`ft_convert` に `if` を1つ足すだけで済みます。
- **`va_list` はポインタで渡す。** `ft_convert` の中で `va_arg` を呼んだときに、`ft_printf` 側の読み取り位置も一緒に進めるためです。値で渡すと、C の規格上、呼び出し元の `ap` はその後使えなくなります。
- **数字は再帰で出す。** 先に `n / 基数` で自分を呼んで上の桁を出してから、`n % 基数` の1桁を出します。バッファや `malloc` を使わずに上の桁から順に出せて、文字数も「再帰で出した文字数 + 1」で求められます。`malloc` を使わないので、メモリリークもありません。
- **`INT_MIN` は `long long` で扱う。** `-2147483648` をプラスにすると `int` に入りきらないので、先に `long long` にコピーしてからプラスにします。
- **`%p` は `unsigned long` で扱う。** 64bit 環境ではアドレスが8バイトあり、`unsigned int`（4バイト）には入りきらないからです。

### 規格で動作が決まっていない場合

次の場合は、C の規格では出力が決まっていません（`%p` に `NULL` は処理系定義、それ以外は未定義動作）。「落ちないこと、`format` の外を読まないこと」を優先し、そのうえで Linux の glibc の `printf` に合わせました。

| 場合 | 規格 | 動作 |
| --- | --- | --- |
| `%s` に `NULL` | 未定義動作 | `(null)` を出力 |
| `%p` に `NULL` | 処理系定義 | `(nil)` を出力 |
| `format` が `%` で終わる（例: `"abc%"`） | 未定義動作 | -1 を返して終了。ただし出力をためていないので、それまでに出した `abc` は取り消せない |
| 知らない変換（例: `%k`） | 未定義動作 | `%k` をそのまま出力 |
| 変換と引数の型が合わない | 未定義動作 | 呼ぶ側の責任なので対応しない |

## Resources

- `man 3 printf`、`man 3 stdarg`、`man 2 write`
  - [printf(3) — Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)
  - [stdarg(3) 日本語版 man](https://manpages.debian.org/unstable/manpages-ja-dev/stdarg.3.ja.html)
- C11 規格の最終草案 N1570: 6.3.1.1（整数拡張）、6.5.2.2（既定の実引数拡張）、7.16（`stdarg.h`）
  - [N1570（open-std.org、PDF）](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)
- [C言語 可変長引数関数について【初心者向け】（Qiita）](https://qiita.com/keitean/items/fd2be6710efe681cc516)

#### 既定の実引数拡張（`%c` を `int` で取り出す理由）

`...` の部分に渡された `char` は `int` に変換されるので、`va_arg` からは `int` でしか取り出せません。そのため `va_arg(ap, int)` で取り出して、そのまま渡しています。根拠は C11 規格（最終草案 N1570）の次の箇所です。

- 6.3.1.1 の2項（整数拡張）: `int` より順位が低い整数型の値は `int` に変換される
- 6.5.2.2 の6〜7項: 関数呼び出しで、`...` の部分の引数には既定の実引数拡張が行われる
- 7.16.1.1（`va_arg`）: 指定した型が、実際の次の引数の型と適合しなければ未定義動作

#### `%p` について

`man 3 printf` に「The void * pointer argument is printed in hexadecimal」と書いてあります。

### AI の使い方

- **テスト:** 本家と出力・返り値を比べるテスト用の `main` を Claude に書いてもらいました。
- **README:** この README は Claude と一緒に書き、内容が自分のコードと合っているか確認しました。
- **翻訳:** 課題の PDF を、Claude で日本語に翻訳しました。
- **学習:** 可変長引数と `va_start` / `va_arg` / `va_end` の動き、`char` が `int` に変換される理由、`%p` でのアドレスの扱い、本家 `printf` の境界ケースでの動作を、Claude に説明してもらいました。
- **コード:** 変換ごとの関数は自分で書き、Claude には考え方の壁打ちとバグの指摘（例: `va_arg` の型、返り値の数え方、`INT_MIN`、括弧の間違い）に使いました。
