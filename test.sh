#!/bin/bash
assert() {
  expected="$1"
  input="$2"

  printf '%s\n' "$input" > tmp.c
  ./9cc tmp.c > tmp.s
  cc -o tmp tmp.s
  ./tmp
  actual="$?"

  if [ "$actual" = "$expected" ]; then
    echo "$input => $actual"
  else
    echo "$input => $expected expected, but got $actual"
    exit 1
  fi
}

assert 1 'int main(){// this is a line comment
return 1;}'
assert 2 'int main(){/* block comment */return 2;}'
assert 3 'int main(){int/* between type and name */x;x=3;return x;}'
assert 7 'int main(){/* first line
second line
third line */return 7;}'
assert 1 'int main(){return 1;// comment at end of line
}'
assert 1 'int main(){return "/* not a comment */"[0]==47;}'

assert 0 'int main(){return 0;}'
assert 3 'int main(){int a;int b;a=1;b=2;return a+b;}'
assert 1 'int main(){if(1)return 1;else return 2;}'
assert 2 'int main(){if(0)return 1;else return 2;}'
assert 5 'int main(){int i;i=0;while(i<5)i=i+1;return i;}'
assert 5 'int main(){int a;int i;a=0;for(i=0;i<5;i=i+1){a=a+1;}return a;}'
assert 3 'int add(int a,int b){return a+b;}int main(){return add(1,2);}'
assert 3 'int main(){int x;int *y;x=3;y=&x;return *y;}'
assert 3 'int main(){int x;x=3;return *&x;}'
assert 7 'int main(){int x;int *y;x=3;y=&x;*y=7;return x;}'
assert 5 'int main(){int x;int *y;int **z;x=5;y=&x;z=&y;return **z;}'
assert 4 'int get(int *p){return *p;}int main(){int x;x=4;return get(&x);}'
assert 6 'int *addr(int *p){return p;}int main(){int x;x=6;return *addr(&x);}'
assert 4 'int main(){int x;return sizeof(x);}'
assert 8 'int main(){int *p;return sizeof(p);}'
assert 4 'int main(){int x;return sizeof(x+3);}'
assert 8 'int main(){int *p;return sizeof(p+3);}'
assert 4 'int main(){int x;int *p;p=&x;return sizeof(*p);}'
assert 4 'int main(){return sizeof(1);}'
assert 4 'int main(){return sizeof(sizeof(1));}'
assert 5 'int main(){int x;x=1;return sizeof(x=3)+x;}'
assert 40 'int main(){int a[10];return sizeof(a);}'
assert 40 'int main(){int a[10];return sizeof((a));}'
assert 4 'int main(){int a[10];return sizeof(*a);}'
assert 40 'int main(){int a[5][2];return sizeof(a);}'
assert 3 'int main(){int a[2];*a=1;*(a+1)=2;int *p;p=a;return *p+*(p+1);}'
assert 3 'int main(){int a[2];a[0]=1;a[1]=2;return a[0]+a[1];}'
assert 7 'int main(){int a[3];int i;i=1;a[0]=3;a[1]=7;return a[i];}'
assert 9 'int main(){int a[2][2];a[0][0]=1;a[0][1]=2;a[1][0]=3;a[1][1]=9;return a[1][1];}'
assert 6 'int main(){int a[3];int *p;a[0]=2;a[1]=4;a[2]=6;p=a;return p[2];}'
assert 8 'int main(){int a[2][2];return sizeof(a[1]);}'
assert 5 'int main(){int a[3];int i;i=1;a[i+1]=5;return a[2];}'

cat > tmp.c <<'EOF'
#include <stdlib.h>
void alloc4(int **p,int a,int b,int c,int d){
  *p=malloc(sizeof(int)*4);
  (*p)[0]=a;(*p)[1]=b;(*p)[2]=c;(*p)[3]=d;
}
EOF
printf '%s\n' 'int main(){int *p;alloc4(&p,1,2,4,8);int *q;q=p+2;return *q;}' > tmp_input.c
./9cc tmp_input.c > tmp.s
cc -o tmp tmp.s tmp.c
./tmp
actual="$?"
if [ "$actual" = 4 ]; then echo "pointer addition => $actual"; else echo "pointer addition => 4 expected, but got $actual"; exit 1; fi
printf '%s\n' 'int main(){int *p;alloc4(&p,1,2,4,8);int *q;q=p+3-1;return *q;}' > tmp_input.c
./9cc tmp_input.c > tmp.s
cc -o tmp tmp.s tmp.c
./tmp
actual="$?"
if [ "$actual" = 4 ]; then echo "pointer addition and subtraction => $actual"; else echo "pointer addition and subtraction => 4 expected, but got $actual"; exit 1; fi
rm -f tmp.c

assert_error() {
  input="$1"

  printf '%s\n' "$input" > tmp.c
  if ./9cc tmp.c > /dev/null 2>&1; then
    echo "$input => error expected, but succeeded"
    exit 1
  else
    echo "$input => error"
  fi
}

assert_error 'int main(){return x;}'
assert_error 'int main(){x=1;return 0;}'
assert_error 'int main(){int x;return *x;}'

assert 3 'int x;int main(){x=3;return x;}'
assert 7 'int x;int main(){x=3;int x;x=7;return x;}'
assert 5 'int *p;int x;int main(){x=5;p=&x;return *p;}'
assert 6 'int a[2];int main(){a[0]=2;a[1]=4;return a[0]+a[1];}'
assert 8 'int a[2][2];int main(){a[1][1]=8;return a[1][1];}'
assert 8 'int *p;int x;int main(){x=4;p=&x;return sizeof(p);}'

assert 3 'int main(){char x[3];x[0]=-1;x[1]=2;int y;y=4;return x[0]+y;}'
assert 1 'int main(){char x;x=255;return x+2;}'
assert 3 'int main(){char *p;char x;x=3;p=&x;return *p;}'
assert 5 'char x;int main(){x=5;return x;}'
assert 7 'int get(char x){return x;}int main(){return get(7);}'
assert 9 'int main(){char a[2][2];a[1][1]=9;return a[1][1];}'
assert 3 'int main(){char a[3];return sizeof(a);}'
assert 5 'int main(){char a[3];char *p;p=a;*(p+1)=5;return a[1];}'
assert 6 'char a[2];int main(){a[1]=6;return a[1];}'

assert 4 'int main(){return sizeof("abc");}'
assert 1 'int main(){return "abc"[0]==97;}'
assert 1 'int main(){char *p;p="abc";return p[2]==99;}'
assert 1 'int main(){return ""[0]==0;}'

printf '%s\n' 'int main(){printf("hello %s","world");return 0;}' > tmp.c
./9cc tmp.c > tmp.s
cc -o tmp tmp.s
output=$(./tmp)
if [ "$output" = "hello world" ]; then echo "string literal printf => $output"; else echo "string literal printf => hello world expected, but got $output"; exit 1; fi

# ファイル入力と複数行エラー表示
printf 'int main(){\n  return 9;\n}\n' > tmp_input.c
./9cc tmp_input.c > tmp.s
cc -o tmp tmp.s
./tmp
actual="$?"
if [ "$actual" = 9 ]; then echo "file input => $actual"; else echo "file input => 9 expected, but got $actual"; exit 1; fi

printf 'int main(){\n  return missing;\n}\n' > tmp.c
if ./9cc tmp.c > /dev/null 2> tmp.err; then
  echo "line number error => error expected, but succeeded"
  exit 1
fi
if grep -q 'tmp.c:2:' tmp.err; then echo "line number error => OK"; else cat tmp.err; exit 1; fi

printf 'int main(){\n  /* comment never ends\n}\n' > tmp.c
if ./9cc tmp.c > /dev/null 2> tmp.err; then
  echo "unterminated block comment => error expected, but succeeded"
  exit 1
fi
if grep -q 'tmp.c:2:.*unterminated block comment' tmp.err; then
  echo "unterminated block comment => OK"
else
  cat tmp.err
  exit 1
fi

echo OK
