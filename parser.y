%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // For strdup
#include "ast.h"    // Include our AST node definitions
#include "symbol_table.h" // Include our Symbol Table definitions

int yylex(void);
void yyerror(const char *s);

// Define the root of the AST here (allocate memory and initialize)
AST_Node* program_ast_root = NULL;

// Define the global Symbol Table
SymbolTable* global_symbol_table = NULL;

// Forward declarations for struct types used in %union
// This helps Bison recognize them correctly when defining the union
struct AST_Node;
struct StatementList;
struct SymbolTableEntry; // Forward declare SymbolTableEntry as well if needed in %union


%}

// Define the type of the semantic values
// %union allows different types to be associated with tokens/non-terminals
%union {
    int int_val;
    double float_val;
    char* string_value; // Corrected typo: string_value
    struct AST_Node* ast_node; // Use struct keyword here as well for clarity
    struct StatementList* stmt_list; // Use struct keyword here as well for clarity
    // Add symbol table related types if needed for semantic values (e.g., SymbolTableEntry*)
}

// Associate types with tokens and non-terminals
%token <string_value> IDENTIFIER // Corrected typo: string_value
%token <float_val> NUMBER // Use float_val for NUMBER token value
// Removed STRING token declaration as it's not currently used in grammar actions
%token PRINT DEF RETURN
%token PLUS MINUS TIMES DIVIDE EQUALS
%token LPAREN RPAREN
%token INVALID

// Define the type for non-terminals that will build AST nodes
%type <ast_node> program statement expression_statement print_statement expression term factor
%type <stmt_list> statements // Define type for the statements list

%%

// Revised program rule to build the root AST node
program:
      /* empty rule: handles an empty input file */ { $$ = create_program_node(NULL); program_ast_root = $$; }
    | statements { $$ = create_program_node($1); program_ast_root = $$; }
    ;

// Rule for a sequence of statements, building a linked list
statements:
      statement { $$ = create_statement_list_node($1); }
    | statements statement { $$ = append_statement_list($1, $2); }
    ;

statement:
      expression_statement { $$ = $1; }
    | print_statement { $$ = $1; }
    /* Add grammar rules for DEF and RETURN if needed, e.g.: */
    // | DEF IDENTIFIER LPAREN /* parameters */ RPAREN /* body */ { $$ = create_function_def_node($2, /* params */, /* body */); }
    // | RETURN expression { $$ = create_return_statement_node($2); }
    | INVALID { printf("Syntax Error: Skipping invalid token.\\n"); yyerrok; $$ = NULL; /* Or create an error node */ }
    ;

expression_statement:
      IDENTIFIER EQUALS expression {
        // Add the identifier to the symbol table when it's assigned a value
        // For simplicity, we assume all assigned variables are TYPE_NUMBER for now.
        // In a real compiler, you'd determine the type from the expression on the right.
        add_symbol(global_symbol_table, $1, TYPE_NUMBER);
        $$ = create_assignment_node(create_identifier_node(strdup($1)), $3); // strdup to copy the identifier name
      }
    ;

print_statement:
      PRINT LPAREN expression RPAREN { $$ = create_print_statement_node($3); }
    ;

expression:
      expression PLUS term   { $$ = create_binary_op_node(PLUS, $1, $3); }
    | expression MINUS term  { $$ = create_binary_op_node(MINUS, $1, $3); }
    | term                   { $$ = $1; }
    ;

term:
      term TIMES factor   { $$ = create_binary_op_node(TIMES, $1, $3); }
    | term DIVIDE factor  { $$ = create_binary_op_node(DIVIDE, $1, $3); }
    | factor              { $$ = $1; }
    ;

factor:
      NUMBER              { $$ = create_float_node($1); } // Create float node for NUMBER
    // Removed STRING rule
    | IDENTIFIER          {
        // When an identifier is used in an expression, look it up in the symbol table
        // This is where you would perform "used before declared" checks.
        // For now, we just create the AST node.
        SymbolTableEntry* entry = lookup_symbol(global_symbol_table, $1);
        if (entry == NULL) {
            fprintf(stderr, "Error: Use of undeclared identifier '%s'\n", $1);
            // In a real compiler, you might handle this error and continue or halt.
            // For now, we'll print the error and create the node anyway.
        }
        $$ = create_identifier_node(strdup($1)); // strdup to copy the identifier name
      }
    | LPAREN expression RPAREN { $$ = $2; } // The node for the parenthesized expression is just the expression node itself
    ;

%%

// Implement the AST node creation functions here

AST_Node* create_number_node(int value) { // This function is not used with NUMBER token now, using create_float_node
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_NUMBER;
    node->value.int_value = value;
    node->left = node->right = node->expression = node->identifier = NULL;
    node->statements = NULL;
    return node;
}

AST_Node* create_float_node(double value) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_NUMBER; // Use NODE_NUMBER type for both int and float for simplicity
    node->value.float_value = value; // Store as float
    node->left = node->right = node->expression = node->identifier = NULL;
    node->statements = NULL;
    return node;
}


AST_Node* create_identifier_node(char* name) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_IDENTIFIER;
    node->value.string_value = name; // Store the duplicated string
    node->left = node->right = node->expression = node->identifier = NULL;
    node->statements = NULL;
    return node;
}

AST_Node* create_binary_op_node(int op_type, AST_Node* left, AST_Node* right) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_BINARY_OP;
    node->value.int_value = op_type; // Store the token type (PLUS, MINUS, etc.)
    node->left = left;
    node->right = right;
    node->expression = node->identifier = NULL;
    node->statements = NULL;
    return node;
}

AST_Node* create_assignment_node(AST_Node* identifier, AST_Node* expression) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_ASSIGNMENT;
    node->identifier = identifier;
    node->expression = expression;
    node->left = node->right = NULL; // Not used for assignment
    node->statements = NULL;
    return node;
}

AST_Node* create_print_statement_node(AST_Node* expression) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_PRINT_STATEMENT;
    node->expression = expression;
    node->left = node->right = node->identifier = NULL; // Not used for print
    node->statements = NULL;
    return node;
}

StatementList* create_statement_list_node(AST_Node* statement) {
    StatementList* list = (StatementList*)malloc(sizeof(StatementList));
    list->statement = statement;
    list->next = NULL;
    return list;
}

StatementList* append_statement_list(StatementList* list, AST_Node* statement) {
    StatementList* new_node = create_statement_list_node(statement);
    StatementList* current = list;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return list; // Return the head of the list
}

AST_Node* create_program_node(StatementList* statements) {
    AST_Node* node = (AST_Node*)malloc(sizeof(AST_Node));
    node->type = NODE_PROGRAM;
    node->statements = statements;
    node->left = node->right = node->expression = node->identifier = NULL; // Not used for program node
    // Value union is not used for program node type
    return node;
}


void yyerror(const char *s) {
    fprintf(stderr, "Parser error: %s\n", s);
}
