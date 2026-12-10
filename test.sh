#!/bin/bash
set -eu

./9cc test.c > tmp.s
cc -o tmp tmp.s
./tmp
echo

# 文字列リテラルを使った外部関数呼び出し
printf '%s\n' 'int main(){printf("hello %s","world");return 0;}' > tmp_input.c
./9cc tmp_input.c > tmp.s
cc -o tmp tmp.s
output=$(./tmp)
if [ "$output" = "hello world" ]; then
  echo "printf integration => OK"
else
  echo "printf integration => expected hello world, got $output"
  exit 1
fi

# ファイル入力と複数行エラー表示
printf 'int main(){\n  return 9;\n}\n' > tmp_input.c
./9cc tmp_input.c > tmp.s
cc -o tmp tmp.s
actual=0
./tmp || actual="$?"
if [ "$actual" = 9 ]; then
  echo "file input => OK"
else
  echo "file input => expected 9, got $actual"
  exit 1
fi

printf 'int main(){\n  return missing;\n}\n' > tmp_input.c
if ./9cc tmp_input.c > /dev/null 2> tmp.err; then
  echo "undefined variable => error expected"
  exit 1
fi
grep -q 'tmp_input.c:2:' tmp.err

assert_compile_error() {
  source="$1"
  label="$2"
  printf '%s\n' "$source" > tmp_input.c
  if ./9cc tmp_input.c > /dev/null 2> tmp.err; then
    echo "$label => error expected"
    exit 1
  fi
  echo "$label => OK"
}

assert_compile_error 'int main(){x=1;return 0;}' "undefined variable assignment"
assert_compile_error 'int main(){int x;return *x;}' "invalid pointer dereference"
assert_compile_error 'int main(){return "unterminated;}' "unterminated string literal"
assert_compile_error 'int f(){return 1;}int f(){return 2;}' "duplicate function"
assert_compile_error 'int f;int f(){return 1;}' "global/function name collision"

printf 'int main(){\n  /* comment never ends\n}\n' > tmp_input.c
if ./9cc tmp_input.c > /dev/null 2> tmp.err; then
  echo "unterminated comment => error expected"
  exit 1
fi
grep -q 'tmp_input.c:2:.*unterminated block comment' tmp.err
echo "unterminated block comment => OK"

echo "integration tests OK"
