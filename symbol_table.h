#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "ast.h" // Include ast.h if symbol table entries need to reference AST nodes or types
#include <stdlib.h> // For size_t

// Define possible data types for identifiers in our simple language
typedef enum {
    TYPE_UNKNOWN, // Default or error type
    TYPE_NUMBER,  // For numeric values (integers or floats)
    // Add other types here as your language grows (e.g., TYPE_STRING, TYPE_BOOLEAN, TYPE_FUNCTION)
} DataType;

// Structure for a single entry in the Symbol Table (used in linked lists for chaining)
typedef struct SymbolTableEntry {
    char* name;       // The name of the identifier (e.g., variable name)
    DataType type;    // The data type of the identifier
    // Add other information as needed:
    // int scope;      // Scope level (for handling nested scopes)
    // void* value;    // For storing constant values or initial values (optional)
    // AST_Node* declaration_node; // Pointer back to the AST node where it was declared (optional)

    struct SymbolTableEntry* next; // Pointer to the next entry in the linked list
} SymbolTableEntry;

// Structure for the Symbol Table itself (using a hash table with separate chaining)
typedef struct SymbolTable {
    size_t size; // The number of buckets in the hash table array
    SymbolTableEntry** buckets; // An array of pointers to SymbolTableEntry (heads of linked lists)
    // Add other information as needed:
    // struct SymbolTable* parent; // Pointer to the parent scope's symbol table (for nested scopes)
} SymbolTable;

// Function prototypes for Symbol Table operations (implemented in symbol_table.c)

// Hash function
size_t hash_string(const char* str, size_t table_size);

// Function to create a new symbol table with a given number of buckets
SymbolTable* create_symbol_table(size_t size);

// Function to destroy the symbol table and free memory
void destroy_symbol_table(SymbolTable* table);

// Function to add a new entry to the symbol table
// Returns 0 on success, -1 if identifier already exists (redefinition error)
int add_symbol(SymbolTable* table, const char* name, DataType type);

// Function to look up an identifier in the symbol table
// Returns the SymbolTableEntry pointer if found, NULL otherwise
SymbolTableEntry* lookup_symbol(SymbolTable* table, const char* name);

// Function to print the contents of the symbol table (for debugging)
void print_symbol_table(SymbolTable* table);


#endif // SYMBOL_TABLE_H
