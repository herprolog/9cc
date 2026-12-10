int assert(int expected,int actual){
  if(expected!=actual){
    printf("FAIL: expected %d, got %d",expected,actual);
    exit(1);
  }
  return 0;
}

int test_0(){// t0_this t0_is t0_a t0_line t0_comment
return 1;}

int test_1(){/* t1_block t1_comment */return 2;}

int test_2(){int/* t2_between t2_type t2_and t2_name */t2_x;t2_x=3;return t2_x;}

int test_3(){/* t3_first t3_line
t3_second t3_line
t3_third t3_line */return 7;}

int test_4(){return 1;// t4_comment t4_at t4_end t4_of t4_line
}

int test_5(){return "/* not a comment */"[0]==47;}

int test_6(){return 0;}

int test_7(){int t7_a;int t7_b;t7_a=1;t7_b=2;return t7_a+t7_b;}

int test_8(){if(1)return 1;else return 2;}

int test_9(){if(0)return 1;else return 2;}

int test_10(){int t10_i;t10_i=0;while(t10_i<5)t10_i=t10_i+1;return t10_i;}

int test_11(){int t11_a;int t11_i;t11_a=0;for(t11_i=0;t11_i<5;t11_i=t11_i+1){t11_a=t11_a+1;}return t11_a;}

int t12_add(int t12_a,int t12_b){return t12_a+t12_b;}int test_12(){return t12_add(1,2);}

int test_13(){int t13_x;int *t13_y;t13_x=3;t13_y=&t13_x;return *t13_y;}

int test_14(){int t14_x;t14_x=3;return *&t14_x;}

int test_15(){int t15_x;int *t15_y;t15_x=3;t15_y=&t15_x;*t15_y=7;return t15_x;}

int test_16(){int t16_x;int *t16_y;int **t16_z;t16_x=5;t16_y=&t16_x;t16_z=&t16_y;return **t16_z;}

int t17_get(int *t17_p){return *t17_p;}int test_17(){int t17_x;t17_x=4;return t17_get(&t17_x);}

int *t18_addr(int *t18_p){return t18_p;}int test_18(){int t18_x;t18_x=6;return *t18_addr(&t18_x);}

int test_19(){int t19_x;return sizeof(t19_x);}

int test_20(){int *t20_p;return sizeof(t20_p);}

int test_21(){int t21_x;return sizeof(t21_x+3);}

int test_22(){int *t22_p;return sizeof(t22_p+3);}

int test_23(){int t23_x;int *t23_p;t23_p=&t23_x;return sizeof(*t23_p);}

int test_24(){return sizeof(1);}

int test_25(){return sizeof(sizeof(1));}

int test_26(){int t26_x;t26_x=1;return sizeof(t26_x=3)+t26_x;}

int test_27(){int t27_a[10];return sizeof(t27_a);}

int test_28(){int t28_a[10];return sizeof((t28_a));}

int test_29(){int t29_a[10];return sizeof(*t29_a);}

int test_30(){int t30_a[5][2];return sizeof(t30_a);}

int test_31(){int t31_a[2];*t31_a=1;*(t31_a+1)=2;int *t31_p;t31_p=t31_a;return *t31_p+*(t31_p+1);}

int test_32(){int t32_a[2];t32_a[0]=1;t32_a[1]=2;return t32_a[0]+t32_a[1];}

int test_33(){int t33_a[3];int t33_i;t33_i=1;t33_a[0]=3;t33_a[1]=7;return t33_a[t33_i];}

int test_34(){int t34_a[2][2];t34_a[0][0]=1;t34_a[0][1]=2;t34_a[1][0]=3;t34_a[1][1]=9;return t34_a[1][1];}

int test_35(){int t35_a[3];int *t35_p;t35_a[0]=2;t35_a[1]=4;t35_a[2]=6;t35_p=t35_a;return t35_p[2];}

int test_36(){int t36_a[2][2];return sizeof(t36_a[1]);}

int test_37(){int t37_a[3];int t37_i;t37_i=1;t37_a[t37_i+1]=5;return t37_a[2];}

int t38_x;int test_38(){t38_x=3;return t38_x;}

int t39_x;int test_39(){t39_x=3;int t39_x;t39_x=7;return t39_x;}

int *t40_p;int t40_x;int test_40(){t40_x=5;t40_p=&t40_x;return *t40_p;}

int t41_a[2];int test_41(){t41_a[0]=2;t41_a[1]=4;return t41_a[0]+t41_a[1];}

int t42_a[2][2];int test_42(){t42_a[1][1]=8;return t42_a[1][1];}

int *t43_p;int t43_x;int test_43(){t43_x=4;t43_p=&t43_x;return sizeof(t43_p);}

int test_44(){char t44_x[3];t44_x[0]=-1;t44_x[1]=2;int t44_y;t44_y=4;return t44_x[0]+t44_y;}

int test_45(){char t45_x;t45_x=255;return t45_x+2;}

int test_46(){char *t46_p;char t46_x;t46_x=3;t46_p=&t46_x;return *t46_p;}

char t47_x;int test_47(){t47_x=5;return t47_x;}

int t48_get(char t48_x){return t48_x;}int test_48(){return t48_get(7);}

int test_49(){char t49_a[2][2];t49_a[1][1]=9;return t49_a[1][1];}

int test_50(){char t50_a[3];return sizeof(t50_a);}

int test_51(){char t51_a[3];char *t51_p;t51_p=t51_a;*(t51_p+1)=5;return t51_a[1];}

char t52_a[2];int test_52(){t52_a[1]=6;return t52_a[1];}

int test_53(){return sizeof("abc");}

int test_54(){return "abc"[0]==97;}

int test_55(){char *t55_p;t55_p="abc";return t55_p[2]==99;}

int test_56(){return ""[0]==0;}

int test_57(){char t57_x;t57_x=2;return t57_x+3;}

int test_58(){char t58_x;t58_x=2;return 3+t58_x;}

int test_59(){char t59_x;t59_x=7;return t59_x-2;}

int review_int_assignment(){int x;x=2147483647+1;return x==(x=2147483647+1);}
int review_char_assignment(){char x;return (x=255)==x;}

int main(){
  assert(1,review_int_assignment());
  assert(1,review_char_assignment());
  assert(1,test_0());
  assert(2,test_1());
  assert(3,test_2());
  assert(7,test_3());
  assert(1,test_4());
  assert(1,test_5());
  assert(0,test_6());
  assert(3,test_7());
  assert(1,test_8());
  assert(2,test_9());
  assert(5,test_10());
  assert(5,test_11());
  assert(3,test_12());
  assert(3,test_13());
  assert(3,test_14());
  assert(7,test_15());
  assert(5,test_16());
  assert(4,test_17());
  assert(6,test_18());
  assert(4,test_19());
  assert(8,test_20());
  assert(4,test_21());
  assert(8,test_22());
  assert(4,test_23());
  assert(4,test_24());
  assert(4,test_25());
  assert(5,test_26());
  assert(40,test_27());
  assert(40,test_28());
  assert(4,test_29());
  assert(40,test_30());
  assert(3,test_31());
  assert(3,test_32());
  assert(7,test_33());
  assert(9,test_34());
  assert(6,test_35());
  assert(8,test_36());
  assert(5,test_37());
  assert(3,test_38());
  assert(7,test_39());
  assert(5,test_40());
  assert(6,test_41());
  assert(8,test_42());
  assert(8,test_43());
  assert(3,test_44());
  assert(1,test_45());
  assert(3,test_46());
  assert(5,test_47());
  assert(7,test_48());
  assert(9,test_49());
  assert(3,test_50());
  assert(5,test_51());
  assert(6,test_52());
  assert(4,test_53());
  assert(1,test_54());
  assert(1,test_55());
  assert(1,test_56());
  assert(5,test_57());
  assert(5,test_58());
  assert(5,test_59());
  assert(4,sizeof("あ"));
  printf("OK");
  return 0;
}
