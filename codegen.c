#include "9cc.h"

static int labelseq=0;

void gen_lval(Node *node){
  if(node->kind==ND_DERFF){ // step16 pointer
    gen(node->lhs);
    printf("  pop rax\n");
    printf("  push rax\n");
    return;
  }
  if(node->kind==ND_STR){
    printf("  lea rax,[rip+.L.str.%d]\n",node->val);
    printf("  push rax\n");
    return;
  }
  if(node->kind==ND_GVAR){
    printf("  lea rax,[rip+%.*s]\n",node->funcname_len,node->funcname);
    printf("  push rax\n");
    return;
  }
  if(node->kind!=ND_LVAR)
    error("left assignment is not a variable");

  printf("  mov rax, rbp\n");
  printf("  sub rax, %d\n",node->offset);
  printf("  push rax\n");
}

void gen_string_literals(){
  if(!string_literals)return;
  printf(".section .rodata\n");
  for(StringLiteral *str=string_literals;str;str=str->next){
    printf(".L.str.%d:\n",str->id);
    printf("  .byte ");
    for(int i=0;i<str->len;i++){
      if(i)printf(",");
      printf("%u",(unsigned char)str->str[i]);
    }
    if(str->len)printf(",");
    printf("0\n");
  }
}

void gen_global_vars(){
  if(!globals)return;
  printf(".bss\n");
  for(GlobalVar *var=globals;var;var=var->next){
    printf(".globl %.*s\n",var->len,var->name);
    printf(".align 8\n");
    printf("%.*s:\n",var->len,var->name);
    printf("  .zero %d\n",type_size(var->ty));
  }
}

void gen_function(Function *fn){
  static char *argreg[]={
    "rdi","rsi","rdx","rcx","r8","r9"
  };
  static char *argreg8[]={
    "dil","sil","dl","cl","r8b","r9b"
  };
  if(fn->param_cnt>6)
    error("too many parameters");
  printf("%.*s:\n",fn->len,fn->name);
  printf("  push rbp\n");
  printf("  mov rbp,rsp\n");
  printf("  sub rsp,%d\n",fn->stack_size);
  for(int i=0;i<fn->param_cnt;i++){
    if(fn->param_types[i]->kind==TY_CHAR)
      printf("  mov BYTE PTR [rbp-%d],%s\n",fn->param_offsets[i],argreg8[i]);
    else
      printf("  mov [rbp-%d],%s\n",fn->param_offsets[i],argreg[i]);
  }
  gen(fn->body);
  printf("  pop rax\n");
  printf("  mov rsp, rbp\n");
  printf("  pop rbp\n");
  printf("  ret\n");
}
  
void gen(Node *node) {
  if(node->kind==ND_ADDR){ // step16 pointer
    gen_lval(node->lhs);
    return;
  }
  if(node->kind==ND_DERFF){ // step16 pointer
    gen(node->lhs);
    printf("  pop rax\n");
    if(node->ty->kind==TY_ARRAY){
      printf("  push rax\n");
      return;
    }
    if(node->ty->kind==TY_INT)
      printf("  movsxd rax,DWORD PTR [rax]\n");
    else if(node->ty->kind==TY_CHAR)
      printf("  movsx rax,BYTE PTR [rax]\n");
    else
      printf("  mov rax,[rax]\n");
    printf("  push rax\n");
    return;
  }
  if(node->kind==ND_FUNCALL){
    static char *argreg[]={
      "rdi","rsi","rdx","rcx","r8","r9"
    };
    if(node->argc>6)error("too many arguments");
    for(int i=0;i<node->argc;i++)gen(node->args[i]);
    for(int i=node->argc-1;i>=0;i--)printf("  pop %s\n",argreg[i]);
    printf("  mov rax,rsp\n");
    printf("  and rsp,-16\n");
    printf("  sub rsp,16\n");
    printf("  mov [rsp],rax\n");
    printf("  xor eax,eax\n");
    printf("  call %.*s\n",node->funcname_len,node->funcname);
    printf("  mov rsp,[rsp]\n");
    printf("  push rax\n");
    return;
  }
  if(node->kind==ND_BLOCK){
    for(int i=0;i<node->stmts_len;i++){
      gen(node->stmts[i]);
      printf("  pop rax\n");
    }
    printf("  push 0\n");
    return;
  }
  if(node->kind==ND_IF){
    int label=labelseq++;
    gen(node->lhs);
    printf("  pop rax\n");
    printf("  cmp rax, 0\n");
    if(node->third){
      printf("  je .Lelse%d\n",label);
      gen(node->rhs);
      printf("  pop rax\n");
      printf("  jmp .Lend%d\n",label);
      printf(".Lelse%d:\n",label);
      gen(node->third);
      printf("  pop rax\n");
      printf(".Lend%d:\n",label);
    }else{
      printf("  je .Lend%d\n",label);
      gen(node->rhs);
      printf("  pop rax\n");
      printf(".Lend%d:\n",label);
    }
    printf("  push 0\n");
    return;
  }
  if(node->kind==ND_WHILE){
    int label=labelseq++;
    printf(".Lbegin%d:\n",label);
    gen(node->lhs);
    printf("  pop rax\n");
    printf("  cmp rax,0\n");
    printf("  je .Lend%d\n",label);
    gen(node->body);
    printf("  pop rax\n");
    printf("  jmp .Lbegin%d\n",label);
    printf(".Lend%d:\n",label);
    printf("  push 0\n");
    return;
  }
  if(node->kind==ND_FOR){
    int label=labelseq++;
    if(node->lhs){
      gen(node->lhs);
      printf("  pop rax\n");
    }
    printf(".Lbegin%d:\n",label);
    if(node->rhs){
      gen(node->rhs);
      printf("  pop rax\n");
      printf("  cmp rax,0\n");
      printf("  je .Lend%d\n",label);
    }
    gen(node->body);
    printf("  pop rax\n");
    if(node->third){
      gen(node->third);
      printf("  pop rax\n");
    }
    printf(" jmp .Lbegin%d\n",label);
    printf(".Lend%d:\n",label);
    printf("  push 0\n");
    return;
  }
  if (node->kind == ND_RETURN) {
    gen(node->lhs);
    printf("  pop rax\n");
    printf("  mov rsp, rbp\n");
    printf("  pop rbp\n");
    printf("  ret\n");
    return;
  }
  switch(node->kind){
  case ND_NUM:
    printf("  push %d\n", node->val);
    return;
  case ND_GVAR:
    gen_lval(node);
    printf("  pop rax\n");
    if(node->ty->kind==TY_ARRAY){
      printf("  push rax\n");
      return;
    }
    if(node->ty->kind==TY_INT)
      printf("  movsxd rax,DWORD PTR [rax]\n");
    else if(node->ty->kind==TY_CHAR)
      printf("  movsx rax,BYTE PTR [rax]\n");
    else
      printf("  mov rax,[rax]\n");
    printf("  push rax\n");
    return;
  case ND_LVAR:
    gen_lval(node);
    printf("  pop rax\n");
    if(node->ty->kind==TY_ARRAY){
      printf("  push rax\n");
      return;
    }
    if(node->ty->kind==TY_INT)
      printf("  movsxd rax,DWORD PTR [rax]\n");
    else if(node->ty->kind==TY_CHAR)
      printf("  movsx rax,BYTE PTR [rax]\n");
    else
      printf("  mov rax,[rax]\n");
    printf("  push rax\n");
    return;
  case ND_ASSIGN:
    gen_lval(node->lhs);
    gen(node->rhs);
    printf("  pop rdi\n");
    printf("  pop rax\n");
    if(node->lhs->ty->kind==TY_INT){
      printf("  mov DWORD PTR [rax],edi\n");
      printf("  movsxd rdi,edi\n");
    }else if(node->lhs->ty->kind==TY_CHAR){
      printf("  mov BYTE PTR [rax],dil\n");
      printf("  movsx rdi,dil\n");
    }else{
      printf("  mov [rax],rdi\n");
    }
    printf("  push rdi\n");
    return;
  }

  gen(node->lhs);
  gen(node->rhs);

  printf("  pop rdi\n");
  printf("  pop rax\n");

  switch (node->kind) {
    case ND_ADD:
      if(node->lhs->ty->kind==TY_PTR){
        int size=type_size(node->lhs->ty->ptr_to);
        printf("  imul rdi,%d\n",size);
      }else if(node->rhs->ty->kind==TY_PTR){
        int size=type_size(node->rhs->ty->ptr_to);
        printf("  imul rax,%d\n",size);
        printf("  add rax,rdi\n");
        break;
      }
      printf("  add rax,rdi\n");
      break;
    case ND_SUB:
      if(node->lhs->ty->kind==TY_PTR){
        int size=type_size(node->lhs->ty->ptr_to);
        printf("  imul rdi,%d\n",size);
      }
      printf("  sub rax,rdi\n");
      break;
    case ND_MUL:
      printf("  imul rax, rdi\n");
      break;
    case ND_DIV:
      printf("  cqo\n");
      printf("  idiv rdi\n");
      break;
    case ND_EQ:
      printf("  cmp rax, rdi\n");
      printf("  sete al\n");
      printf("  movzb rax, al\n");
      break;
    case ND_NE:
      printf("  cmp rax, rdi\n");
      printf("  setne al\n");
      printf("  movzb rax, al\n");
      break;
    case ND_LT:
      printf("  cmp rax, rdi\n");
      printf("  setl al\n");
      printf("  movzb rax, al\n");
      break;
    case ND_LE:
      printf("  cmp rax, rdi\n");
      printf("  setle al\n");
      printf("  movzb rax, al\n");
      break;
  }

  printf("  push rax\n");
}
