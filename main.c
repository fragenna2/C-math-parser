#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  TOKEN_TYPE_NUMBER,
  TOKEN_TYPE_OPERATOR,
  TOKEN_TYPE_BRACET
} TokenType;

typedef enum {
  TOKEN_VALUE_TYPE_INT,
  TOKEN_VALUE_TYPE_FLOAT,
  TOKEN_VALUE_TYPE_SYMBOL
} TokenValueType;

typedef struct {
  TokenType token_type;
  TokenValueType token_value_type;
  union {
    int i_value;
    float f_value;
    char symbol;
  } value;
} Token;

typedef struct {
  size_t count;
  Token *list;
} TokenList;

// Declaration of the mathods

void handle_expression(char *expression, TokenList *token_list);
void resolve_expression(TokenList *token_list);

void is_number(char c, TokenList *token_list);
void is_symbol(char c, TokenList *token_list);

int apply(int a, int b, char op);
bool has_precedence(char op1, char op2);

void add_to_tokens_list(TokenList *list, Token token);

void add_to_tokens_i(TokenList *list, TokenType token_type, int value);
void add_to_tokens_f(TokenList *list, TokenType token_type, float value);
void add_to_tokens_symbol(TokenList *list, TokenType token_type,
                          TokenValueType type, char symbol);

TokenList *init_token_list(size_t size);
void free_list(TokenList *list);

// Main method

int main(int argc, char **argv) {
  if (argc != 2)
    exit(-1);

  char *expression = argv[1];
  size_t expression_size = strlen(argv[1]);

  TokenList *token_list = init_token_list(expression_size);

#ifdef DEBUG
  printf("The passed string is long %zu, and the string is: %s\n",
         expression_size, expression);
#endif

  handle_expression(expression, token_list);
  resolve_expression(token_list);

  free_list(token_list);
  return 0;
}

// ======== Main methods ===========

void handle_expression(char *expression, TokenList *token_list) {
  while (*expression != '\0') {
    const char c = *expression;

    if (isdigit(c)) {
      is_number(c, token_list);
    } else {
      is_symbol(c, token_list);
    }

    expression++;
  }
}

void resolve_expression(TokenList *token_list) {
  int operands[128];
  char operators[128];
  int op_top = 0; // cima stack operandi
  int or_top = 0; // cima stack operatori

  for (size_t i = 0; i < token_list->count; i++) {
    Token t = token_list->list[i];

    if (t.token_type == TOKEN_TYPE_NUMBER) {
      operands[op_top++] = t.value.i_value;

    } else if (t.token_type == TOKEN_TYPE_OPERATOR) {
      // applica operatori con precedenza >= corrente
      while (or_top > 0 &&
             has_precedence(t.value.i_value, operators[or_top - 1])) {
        int b = operands[--op_top];
        int a = operands[--op_top];
        operands[op_top++] = apply(a, b, operators[--or_top]);
      }
      operators[or_top++] = t.value.i_value;

    } else if (t.token_type == TOKEN_TYPE_BRACET) {
      if (t.value.symbol == '(') {
        operators[or_top++] = '(';
      } else { // ')'
        while (operators[or_top - 1] != '(') {
          int b = operands[--op_top];
          int a = operands[--op_top];
          operands[op_top++] = apply(a, b, operators[--or_top]);
        }
        or_top--; // rimuovi '('
      }
    }
  }

  // applica gli operatori rimasti
  while (or_top > 0) {
    int b = operands[--op_top];
    int a = operands[--op_top];
    operands[op_top++] = apply(a, b, operators[--or_top]);
  }

  printf("Result: %d\n", operands[0]);
}

// ========= Helper methods ===========
int apply(int a, int b, char op) {
  switch (op) {
  case '+':
    return a + b;
  case '-':
    return a - b;
  case '*':
    return a * b;
  case '/':
    if (b == 0) {
      fprintf(stderr, "Divisione per zero\n");
      exit(-1);
    }
    return a / b;
  }
  return 0;
}

// ritorna true se op1 ha precedenza <= op2
bool has_precedence(char op1, char op2) {
  if (op2 == '(' || op2 == ')')
    return false;
  if ((op1 == '*' || op1 == '/') && (op2 == '+' || op2 == '-'))
    return false;
  return true;
}

// stdtod
void is_number(char c, TokenList *token_list) {
  if (isdigit(c))
    add_to_tokens_i(token_list, TOKEN_TYPE_NUMBER, c - '0');
  // add_to_tokens(token_list, MP_TYPE_NUMBER, c - '0', true);
}

void is_symbol(char c, TokenList *token_list) {
  if (!isascii(c))
    exit(-1);

  static char brakets[] = {'(', ')'};
  static char operators[] = {'+', '-', '*', '/'};

  for (size_t i = 0; i < sizeof(brakets); i++) {
    if (c == brakets[i]) {
      add_to_tokens_symbol(token_list, TOKEN_TYPE_BRACET,
                           TOKEN_VALUE_TYPE_SYMBOL, c);
      // add_to_tokens(token_list, MP_TYPE_BRACET, c, true);
      return;
    }
  }

  for (size_t i = 0; i < sizeof(operators); i++) {
    if (c == operators[i]) {
      add_to_tokens_symbol(token_list, TOKEN_TYPE_OPERATOR,
                           TOKEN_VALUE_TYPE_SYMBOL, c);
      // add_to_tokens(token_list, MP_TYPE_OPERATOR, c, true);
      return;
    }
  }

  if (!isdigit(c)) {
    fprintf(stderr, "Symbol not fond: '%c'\n", c);
    exit(-1);
  }

  printf("Symbol not implemented yed!");
}

void add_to_tokens_list(TokenList *list, Token token) {
  if (!list)
    exit(-1);

  list->list[list->count++] = token;
}

void add_to_tokens_i(TokenList *list, TokenType type, int value) {
  if (!list)
    exit(-1);

  list->list[list->count++] = (Token){.token_type = type,
                                      .token_value_type = TOKEN_VALUE_TYPE_INT,
                                      .value.i_value = value};
}

void add_to_tokens_f(TokenList *list, TokenType type, float value) {
  if (!list)
    exit(-1);

  list->list[list->count++] =
      (Token){.token_type = type,
              .token_value_type = TOKEN_VALUE_TYPE_FLOAT,
              .value.f_value = value};
}

void add_to_tokens_symbol(TokenList *list, TokenType token_type,
                          TokenValueType value_type, char symbol) {
  if (!list)
    exit(-1);

  list->list[list->count++] = (Token){.token_type = token_type,
                                      .token_value_type = value_type,
                                      .value.symbol = symbol};
}

TokenList *init_token_list(size_t size) {
  TokenList *tokens = malloc(sizeof(TokenList));
  if (!tokens) {
    perror("Error happended while allocating memory");
    return NULL;
  }

  tokens->list = malloc(sizeof(Token) * size);
  tokens->count = 0;

  return tokens;
}

void free_list(TokenList *list) {
  if (!list)
    return;

  free(list->list);
  free(list);
}
