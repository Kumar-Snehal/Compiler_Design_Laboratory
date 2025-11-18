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
     OR = 258,
     AND = 259,
     RANG = 260,
     LANG = 261,
     EQUAL = 262,
     MINUS = 263,
     PLUS = 264,
     DIV = 265,
     MUL = 266,
     LPAR = 267,
     RPAR = 268,
     LCURL = 269,
     RCURL = 270,
     ASSIGNMENT = 271,
     SEMICOLON = 272,
     ELSE = 273,
     END = 274,
     IF = 275,
     INT = 276,
     DO = 277,
     FLOAT = 278,
     NOT = 279,
     PRINT = 280,
     PROG = 281,
     SCAN = 282,
     THEN = 283,
     WHILE = 284,
     ID = 285,
     IC = 286,
     FC = 287,
     STR = 288
   };
#endif
/* Tokens.  */
#define OR 258
#define AND 259
#define RANG 260
#define LANG 261
#define EQUAL 262
#define MINUS 263
#define PLUS 264
#define DIV 265
#define MUL 266
#define LPAR 267
#define RPAR 268
#define LCURL 269
#define RCURL 270
#define ASSIGNMENT 271
#define SEMICOLON 272
#define ELSE 273
#define END 274
#define IF 275
#define INT 276
#define DO 277
#define FLOAT 278
#define NOT 279
#define PRINT 280
#define PROG 281
#define SCAN 282
#define THEN 283
#define WHILE 284
#define ID 285
#define IC 286
#define FC 287
#define STR 288




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 32 "22CS02009_KumarSnehal_A11.y"
{
  char str[32];
  struct{
    char addr[32];
    char code[2048];
  } node;
}
/* Line 1489 of yacc.c.  */
#line 123 "y.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

