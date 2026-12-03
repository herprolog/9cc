#!/bin/bash
assert() {
  expected="$1"
  input="$2"

  ./9cc "$input" > tmp.s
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

assert_error() {
  input="$1"

  if ./9cc "$input" > /dev/null 2>&1; then
    echo "$input => error expected, but succeeded"
    exit 1
  else
    echo "$input => error"
  fi
}

assert_error 'int main(){return x;}'
assert_error 'int main(){x=1;return 0;}'
assert_error 'int main(){int x;return *x;}'

echo OK
