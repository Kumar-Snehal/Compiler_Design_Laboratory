/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    OR = 258,                      /* OR  */
    AND = 259,                     /* AND  */
    EQUAL = 260,                   /* EQUAL  */
    LANG = 261,                    /* LANG  */
    RANG = 262,                    /* RANG  */
    PLUS = 263,                    /* PLUS  */
    MINUS = 264,                   /* MINUS  */
    MUL = 265,                     /* MUL  */
    DIV = 266,                     /* DIV  */
    LPAR = 267,                    /* LPAR  */
    RPAR = 268,                    /* RPAR  */
    LCURL = 269,                   /* LCURL  */
    RCURL = 270,                   /* RCURL  */
    ASSIGNMENT = 271,              /* ASSIGNMENT  */
    SEMICOLON = 272,               /* SEMICOLON  */
    ELSE = 273,                    /* ELSE  */
    END = 274,                     /* END  */
    IF = 275,                      /* IF  */
    INT = 276,                     /* INT  */
    DO = 277,                      /* DO  */
    FLOAT = 278,                   /* FLOAT  */
    NOT = 279,                     /* NOT  */
    PRINT = 280,                   /* PRINT  */
    PROG = 281,                    /* PROG  */
    SCAN = 282,                    /* SCAN  */
    THEN = 283,                    /* THEN  */
    WHILE = 284,                   /* WHILE  */
    ID = 285,                      /* ID  */
    IC = 286,                      /* IC  */
    FC = 287,                      /* FC  */
    STR = 288                      /* STR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define OR 258
#define AND 259
#define EQUAL 260
#define LANG 261
#define RANG 262
#define PLUS 263
#define MINUS 264
#define MUL 265
#define DIV 266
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

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 32 "22CS02009_KumarSnehal_A10_2.y"

  char str[32];
  struct{
    char addr[32];
    char code[2048];
  } node;

#line 141 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
