#include "symbol_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Simple hash function (DJB2)
size_t hash_string(const char* str, size_t table_size) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % table_size;
}

// Function to create a new symbol table with a given number of buckets
SymbolTable* create_symbol_table(size_t size) {
    SymbolTable* table = (SymbolTable*)malloc(sizeof(SymbolTable));
    if (table == NULL) {
        perror("Failed to allocate memory for SymbolTable");
        exit(EXIT_FAILURE);
    }

    table->size = size;
    table->buckets = (SymbolTableEntry**)calloc(size, sizeof(SymbolTableEntry*)); // Use calloc to initialize pointers to NULL
    if (table->buckets == NULL) {
        perror("Failed to allocate memory for SymbolTable buckets");
        free(table);
        exit(EXIT_FAILURE);
    }

    // Initialize all bucket heads to NULL
    for (size_t i = 0; i < size; i++) {
        table->buckets[i] = NULL;
    }

    return table;
}

// Function to destroy the symbol table and free memory
void destroy_symbol_table(SymbolTable* table) {
    if (table == NULL) return;

    // Iterate through each bucket
    for (size_t i = 0; i < table->size; i++) {
        SymbolTableEntry* current = table->buckets[i];
        SymbolTableEntry* next;
        // Iterate through the linked list in the bucket and free entries
        while (current != NULL) {
            next = current->next;
            free(current->name); // Free the duplicated string name
            free(current);      // Free the entry itself
            current = next;
        }
    }

    // Free the buckets array
    free(table->buckets);
    // Free the table structure
    free(table);
}

// Function to add a new entry to the symbol table
// Returns 0 on success, -1 if identifier already exists (redefinition error)
int add_symbol(SymbolTable* table, const char* name, DataType type) {
    if (table == NULL || name == NULL) return -1;

    // Calculate the bucket index using the hash function
    size_t index = hash_string(name, table->size);

    // Check if the symbol already exists in this bucket's linked list
    SymbolTableEntry* current = table->buckets[index];
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            // Symbol already exists (redefinition error)
            fprintf(stderr, "Error: Redefinition of identifier '%s'\n", name);
            return -1;
        }
        current = current->next;
    }

    // Create a new symbol table entry
    SymbolTableEntry* new_entry = (SymbolTableEntry*)malloc(sizeof(SymbolTableEntry));
    if (new_entry == NULL) {
        perror("Failed to allocate memory for SymbolTableEntry");
        exit(EXIT_FAILURE);
    }

    new_entry->name = strdup(name); // Duplicate the name string
    if (new_entry->name == NULL) {
        perror("Failed to duplicate identifier name");
        free(new_entry);
        exit(EXIT_FAILURE);
    }
    new_entry->type = type;
    new_entry->next = NULL;

    // Add the new entry to the head of the linked list in the bucket
    new_entry->next = table->buckets[index];
    table->buckets[index] = new_entry;

    return 0; // Success
}

// Function to look up an identifier in the symbol table
// Returns the SymbolTableEntry pointer if found, NULL otherwise
SymbolTableEntry* lookup_symbol(SymbolTable* table, const char* name) {
    if (table == NULL || name == NULL) return NULL;

    // Calculate the bucket index
    size_t index = hash_string(name, table->size);

    // Traverse the linked list in the bucket
    SymbolTableEntry* current = table->buckets[index];
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            // Symbol found
            return current;
        }
        current = current->next;
    }

    // Symbol not found
    return NULL;
}

// Function to print the contents of the symbol table (for debugging)
void print_symbol_table(SymbolTable* table) {
    if (table == NULL) {
        printf("Symbol Table is NULL.\n");
        return;
    }

    printf("\n--- Symbol Table Contents ---\n");
    for (size_t i = 0; i < table->size; i++) {
        SymbolTableEntry* current = table->buckets[i];
        if (current != NULL) {
            printf("Bucket %zu:\n", i);
            while (current != NULL) {
                printf("  Name: %s, Type: %s\n",
                       current->name,
                       (current->type == TYPE_NUMBER) ? "NUMBER" : "UNKNOWN");
                current = current->next;
            }
        }
    }
    printf("-----------------------------\n");
}
