/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     IDENTIFIER = 258,
     NUMBER = 259,
     PRINT = 260,
     DEF = 261,
     RETURN = 262,
     PLUS = 263,
     MINUS = 264,
     TIMES = 265,
     DIVIDE = 266,
     EQUALS = 267,
     LPAREN = 268,
     RPAREN = 269,
     INVALID = 270
   };
#endif
/* Tokens.  */
#define IDENTIFIER 258
#define NUMBER 259
#define PRINT 260
#define DEF 261
#define RETURN 262
#define PLUS 263
#define MINUS 264
#define TIMES 265
#define DIVIDE 266
#define EQUALS 267
#define LPAREN 268
#define RPAREN 269
#define INVALID 270




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 28 "parser.y"
{
    int int_val;
    double float_val;
    char* string_value; // Corrected typo: string_value
    struct AST_Node* ast_node; // Use struct keyword here as well for clarity
    struct StatementList* stmt_list; // Use struct keyword here as well for clarity
    // Add symbol table related types if needed for semantic values (e.g., SymbolTableEntry*)
}
/* Line 1529 of yacc.c.  */
#line 88 "parser.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

