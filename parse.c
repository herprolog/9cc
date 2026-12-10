#include "9cc.h"

Type int_ty={TY_INT,NULL};
Type char_ty={TY_CHAR,NULL};

Node *new_node(NodeKind kind, Node *lhs, Node *rhs) {
  Node *node = calloc(1, sizeof(Node));
  node->kind = kind;
  node->lhs = lhs;
  node->rhs = rhs;
  node->ty = &int_ty;
  return node;
}

Node *new_num(int val){
  Node *node=calloc(1,sizeof(Node));
  node->kind=ND_NUM;
  node->val=val;
  node->ty=&int_ty;
  return node;
}

typedef struct LVar LVar;

struct LVar{
  LVar *next;
  char *name;
  int len;
  int offset;
  Type *ty;
};

LVar *locals;

GlobalVar *globals;
StringLiteral *string_literals;
static int string_literal_count;

GlobalVar *find_gvar(Token *tok){
  for(GlobalVar *var=globals;var;var=var->next)
    if(var->len==tok->len&&!memcmp(tok->str,var->name,var->len))
      return var;
  return NULL;
}

LVar *find_lvar(Token *tok){
  for(LVar *var=locals;var;var=var->next)
    if(var->len==tok->len&&!memcmp(tok->str,var->name,var->len))
      return var;
  return NULL;
}

int type_size(Type *ty){
  if(ty->kind==TY_INT)return 4;
  if(ty->kind==TY_CHAR)return 1;
  if(ty->kind==TY_PTR)return 8;
  return type_size(ty->ptr_to)*ty->array_size;
}

Type *array_of(Type *base,int size){
  Type *ty=calloc(1,sizeof(Type));
  ty->kind=TY_ARRAY;
  ty->ptr_to=base;
  ty->array_size=size;
  return ty;
}

Type *pointer_to(Type *base){
  Type *ty=calloc(1,sizeof(Type));
  ty->kind=TY_PTR;
  ty->ptr_to=base;
  return ty;
}

Node *decay(Node *node){
  if(node->ty->kind!=TY_ARRAY)
    return node;
  Node *addr=calloc(1,sizeof(Node));
  addr->kind=ND_ADDR;
  addr->lhs=node;
  addr->ty=pointer_to(node->ty->ptr_to);
  return addr;
}

Type *read_type(){
  Type *ty;
  if(consume_token(TK_INT))
    ty=&int_ty;
  else if(consume_token(TK_CHAR))
    ty=&char_ty;
  else
    error_at(token->str,"expected a type");
  while(consume("*"))
    ty=pointer_to(ty);
  return ty;
}

LVar *new_lvar(Token *tok,Type *ty){
  if(find_lvar(tok))
    error_at(tok->str,"duplicate variable");
  LVar *lvar=calloc(1,sizeof(LVar));
  lvar->next=locals;
  lvar->name=tok->str;
  lvar->len=tok->len;
  lvar->ty=ty;
  int size=type_size(ty);
  if(size<8)size=8;
  if(locals)
    lvar->offset=locals->offset+size;
  else
    lvar->offset=size;
  locals=lvar;
  return lvar;
}

void program();
Node *stmt();
Node *assign();
Node *expr();
Node *equality();
Node *relational();
Node *add();
Node *mul();
Node *unary();
Node *postfix();
Node *primary();

Function *functions;

Function *find_func(Token *tok){
  for(Function *fn=functions;fn;fn=fn->next)
    if(fn->len==tok->len&&!memcmp(fn->name,tok->str,fn->len))
      return fn;
  return NULL;
}

Node *assign(){
  Node *node=equality();
  if(consume("=")){
    node=decay(node);
    node=new_node(ND_ASSIGN,node,decay(assign()));
    node->ty=node->lhs->ty;
  }
  return node;
}

// expr = equality
extern Node *expr() {
  return assign();
}

Node *stmt() {
  Node *node;
  if(consume("{")){
    node=calloc(1,sizeof(Node));
    node->kind=ND_BLOCK;
    while(!consume("}")){
      if(at_eof())
	error_at(token->str,"expected '}'");
      if(node->stmts_len==node->stmts_cap){
	node->stmts_cap=node->stmts_cap?node->stmts_cap*2:4;
	node->stmts=realloc(node->stmts,sizeof(Node*)*node->stmts_cap);
      }
      node->stmts[node->stmts_len++]=stmt();
    }
    return node;
  }
  if(token->kind==TK_INT||token->kind==TK_CHAR){ // step18 pointer and char types
    Type *ty=read_type();
    Token *tok=consume_ident();
    if(!tok)
      error_at(token->str,"expected a variable name");
    int sizes[16];
    int count=0;
    while(consume("[")){
      if(count==16)error_at(token->str,"too many array dimensions");
      sizes[count++]=expect_number();
      if(sizes[count-1]<=0)error_at(token->str,"array size must be positive");
      expect("]");
    }
    for(int i=count-1;i>=0;i--)
      ty=array_of(ty,sizes[i]);
    new_lvar(tok,ty);
    if(!consume(";"))
      error_at(token->str,"You need ';'");
    return new_num(0);
  }
  if(consume_token(TK_IF)){
    node=calloc(1,sizeof(Node));
    node->kind=ND_IF;
    expect("(");
    node->lhs=decay(expr());
    expect(")");
    node->rhs=stmt();
    if(consume_token(TK_ELSE))
      node->third=stmt();
    return node;
  }
  if(consume_token(TK_WHILE)){
    node=calloc(1,sizeof(Node));
    node->kind=ND_WHILE;
    expect("(");
    node->lhs=decay(expr());
    expect(")");
    node->body=stmt();
    return node;
  }
  if(consume_token(TK_FOR)){
    node=calloc(1,sizeof(Node));
    node->kind=ND_FOR;
    expect("(");
    if(!consume(";")){
      node->lhs=decay(expr());
      expect(";");
    }
    if(!consume(";")){
      node->rhs=decay(expr());
      expect(";");
    }
    if(!consume(")")){
      node->third=decay(expr());
      expect(")");
    }
    node->body=stmt();
    return node;
  }
  if (consume_token(TK_RETURN)) {
    node = calloc(1, sizeof(Node));
    node->kind = ND_RETURN;
    node->lhs = decay(expr());
  } else {
    node = expr();
  }

  if (!consume(";"))
    error_at(token->str, "You need ';'");
  return node;
}

void program(){
  Function head={0};
  Function *cur=&head;
  GlobalVar ghead={0};
  GlobalVar *gcur=&ghead;
  while(!at_eof()){
    Type *ty=read_type();
    Token *name=consume_ident();
    if(!name)
      error_at(token->str,"expected a function or variable name");
    if(consume("(")){
      if(find_func(name)||find_gvar(name))
        error_at(name->str,"duplicate function or global variable");
      Function *fn=calloc(1,sizeof(Function));
      fn->name=name->str;
      fn->len=name->len;
      fn->ty=ty;
      locals=NULL;
      if(!consume(")")){
        do{
          Type *param_ty=read_type();
          Token *param=consume_ident();
          if(!param)
            error_at(token->str,"expected a parameter name");
          LVar *var=new_lvar(param,param_ty);
          fn->param_cnt++;
          fn->param_offsets=realloc(fn->param_offsets,sizeof(int)*fn->param_cnt);
          fn->param_offsets[fn->param_cnt-1]=var->offset;
          fn->param_types=realloc(fn->param_types,sizeof(Type*)*fn->param_cnt);
          fn->param_types[fn->param_cnt-1]=param_ty;
        }while(consume(","));
        expect(")");
      }
      cur->next=fn;
      cur=fn;
      functions=head.next;
      fn->body=stmt();
      if(locals)
        fn->stack_size=locals->offset;
    }else{
      int sizes[16];
      int count=0;
      while(consume("[")){
        if(count==16)error_at(token->str,"too many array dimensions");
        sizes[count++]=expect_number();
        if(sizes[count-1]<=0)error_at(token->str,"array size must be positive");
        expect("]");
      }
      for(int i=count-1;i>=0;i--)
        ty=array_of(ty,sizes[i]);
      if(find_gvar(name)||find_func(name))
        error_at(name->str,"duplicate global variable or function");
      GlobalVar *var=calloc(1,sizeof(GlobalVar));
      var->name=name->str;
      var->len=name->len;
      var->ty=ty;
      gcur->next=var;
      gcur=var;
      globals=ghead.next;
      expect(";");
    }
  }
  functions=head.next;
  globals=ghead.next;
}

Node *equality() {
  Node *node = decay(relational());

  for (;;) {
    if (consume("=="))
      node = new_node(ND_EQ, node, decay(relational()));
    else if (consume("!="))
      node = new_node(ND_NE, node, decay(relational()));
    else
      return node;
  }
}

// relational = add ("<" add | "<=" add | ">" add | ">=" add)*
Node *relational() {
  Node *node = decay(add());

  for (;;) {
    if (consume("<"))
      node = new_node(ND_LT, node, decay(add()));
    else if (consume("<="))
      node = new_node(ND_LE, node, decay(add()));
    else if (consume(">"))
      node = new_node(ND_LT, decay(add()), node);
    else if (consume(">="))
      node = new_node(ND_LE, decay(add()), node);
    else
      return node;
  }
}

// Integer types undergo integer promotion in arithmetic expressions.
static bool is_integer_type(Type *ty){
  return ty->kind==TY_INT||ty->kind==TY_CHAR;
}

// add = mul ("+" mul | "-" mul)*
Node *add() {
  Node *node = decay(mul());

  for (;;) {
    if (consume("+")){
      Node *rhs=decay(mul());
      if(node->ty->kind==TY_PTR&&is_integer_type(rhs->ty)){
        node=new_node(ND_ADD,node,rhs);
        node->ty=node->lhs->ty;
      }else if(is_integer_type(node->ty)&&rhs->ty->kind==TY_PTR){
        node=new_node(ND_ADD,node,rhs);
        node->ty=node->rhs->ty;
      }else if(is_integer_type(node->ty)&&is_integer_type(rhs->ty)){
        node=new_node(ND_ADD,node,rhs);
        node->ty=&int_ty;
      }else{
        error_at(token->str,"invalid operands to pointer addition");
      }
    }else if(consume("-")){
      Node *rhs=decay(mul());
      if(node->ty->kind==TY_PTR&&is_integer_type(rhs->ty)){
        node=new_node(ND_SUB,node,rhs);
        node->ty=node->lhs->ty;
      }else if(is_integer_type(node->ty)&&is_integer_type(rhs->ty)){
        node=new_node(ND_SUB,node,rhs);
        node->ty=&int_ty;
      }else{
        error_at(token->str,"invalid operands to pointer subtraction");
      }
    }else{
      return node;
    }
  }
}


// mul = unary ("*" unary | "/" unary)*
Node *mul() {
  Node *node = decay(unary());

  for (;;) {
    if (consume("*"))
      node = new_node(ND_MUL, node, decay(unary()));
    else if (consume("/"))
      node = new_node(ND_DIV, node, decay(unary()));
    else
      return node;
  }
}

// unary = "sizeof" unary | ("+" | "-" | "&" | "*") unary | postfix
Node *unary() {
  if(consume_token(TK_SIZEOF)){
    Node *node=unary();
    Type *ty=node->ty;
    if(node->kind==ND_ADDR&&node->lhs->ty->kind==TY_ARRAY)
      ty=node->lhs->ty;
    return new_num(type_size(ty));
  }
  if (consume("+"))
    return unary();
  if (consume("-"))
    return new_node(ND_SUB, new_num(0), unary());
  if(consume("&")){ // step16 pointer
    Node *node=calloc(1,sizeof(Node));
    node->kind=ND_ADDR;
    node->lhs=unary();
    node->ty=pointer_to(node->lhs->ty);
    return node;
  }
  if(consume("*")){ // step16 pointer
    Node *node=calloc(1,sizeof(Node));
    node->kind=ND_DERFF;
    node->lhs=decay(unary());
    if(!node->lhs->ty||node->lhs->ty->kind!=TY_PTR)
      error_at(token->str,"invalid pointer dereference");
    node->ty=node->lhs->ty->ptr_to;
    return node;
  }
  return postfix();
}

Node *postfix(){
  Node *node=primary();
  for(;;){
    if(consume("[")){
      Node *idx=expr();
      expect("]");
      node=decay(node);
      idx=decay(idx);
      if(node->ty->kind!=TY_PTR||idx->ty->kind!=TY_INT)
        error_at(token->str,"invalid array subscript");
      Node *add=new_node(ND_ADD,node,idx);
      add->ty=node->ty;
      node=new_node(ND_DERFF,add,NULL);
      node->ty=add->ty->ptr_to;
    }else{
      return node;
    }
  }
}

// primary = "(" expr ")" | num | ident
Node *primary() {
  if(token->kind==TK_STR){
    Token *tok=token;
    token=token->next;
    StringLiteral *str=calloc(1,sizeof(StringLiteral));
    str->str=tok->str;
    str->len=tok->len;
    str->id=string_literal_count++;
    StringLiteral **cur=&string_literals;
    while(*cur)cur=&(*cur)->next;
    *cur=str;
    Node *node=calloc(1,sizeof(Node));
    node->kind=ND_STR;
    node->val=str->id;
    node->ty=array_of(&char_ty,tok->len+1);
    return node;
  }
  if (consume("(")) {
    Node *node = expr();
    expect(")");
    return node;
  }
  if(token->kind==TK_NUM)
    return new_num(expect_number());
  
  Token *tok = consume_ident();
  if(!tok)
    error_at(token->str,"expexted an expression");
  if(consume("(")){
    Node *node = calloc(1, sizeof(Node));
    node->kind=ND_FUNCALL;
    node->funcname=tok->str;
    node->funcname_len=tok->len;
    Function *fn=find_func(tok);
    node->ty=fn?fn->ty:&int_ty;
    if(!consume(")")){
      do{
	node->args=realloc(node->args,sizeof(Node*)*(node->argc+1));
	node->args[node->argc++]=expr();
      }while(consume(","));
      expect(")");
    }
    return node;
  }
  Node *node=calloc(1,sizeof(Node));
  LVar *lvar=find_lvar(tok);
  if(lvar){
    node->kind=ND_LVAR;
    node->offset=lvar->offset;
    node->ty=lvar->ty;
    return node;
  }
  GlobalVar *gvar=find_gvar(tok);
  if(!gvar)
    error_at(tok->str,"undefined variable");
  node->kind=ND_GVAR;
  node->funcname=gvar->name;
  node->funcname_len=gvar->len;
  node->ty=gvar->ty;
  return node;
}
