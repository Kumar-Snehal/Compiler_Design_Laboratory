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
    IC = 258,                      /* IC  */
    ID = 259,                      /* ID  */
    FC = 260,                      /* FC  */
    STR = 261,                     /* STR  */
    PLUS = 262,                    /* PLUS  */
    MINUS = 263,                   /* MINUS  */
    MUL = 264,                     /* MUL  */
    DIV = 265,                     /* DIV  */
    EQUAL = 266,                   /* EQUAL  */
    LANG = 267,                    /* LANG  */
    RANG = 268,                    /* RANG  */
    LPAR = 269,                    /* LPAR  */
    RPAR = 270,                    /* RPAR  */
    LCURL = 271,                   /* LCURL  */
    RCURL = 272,                   /* RCURL  */
    ASSIGNMENT = 273,              /* ASSIGNMENT  */
    SEMICOLON = 274,               /* SEMICOLON  */
    AND = 275,                     /* AND  */
    ELSE = 276,                    /* ELSE  */
    END = 277,                     /* END  */
    IF = 278,                      /* IF  */
    INT = 279,                     /* INT  */
    DO = 280,                      /* DO  */
    FLOAT = 281,                   /* FLOAT  */
    CHAR = 282,                    /* CHAR  */
    BOOL = 283,                    /* BOOL  */
    NOT = 284,                     /* NOT  */
    OR = 285,                      /* OR  */
    OUT = 286,                     /* OUT  */
    START = 287,                   /* START  */
    READ = 288,                    /* READ  */
    THEN = 289,                    /* THEN  */
    WHILE = 290                    /* WHILE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define IC 258
#define ID 259
#define FC 260
#define STR 261
#define PLUS 262
#define MINUS 263
#define MUL 264
#define DIV 265
#define EQUAL 266
#define LANG 267
#define RANG 268
#define LPAR 269
#define RPAR 270
#define LCURL 271
#define RCURL 272
#define ASSIGNMENT 273
#define SEMICOLON 274
#define AND 275
#define ELSE 276
#define END 277
#define IF 278
#define INT 279
#define DO 280
#define FLOAT 281
#define CHAR 282
#define BOOL 283
#define NOT 284
#define OR 285
#define OUT 286
#define START 287
#define READ 288
#define THEN 289
#define WHILE 290

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
