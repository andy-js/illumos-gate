#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
# define U(x) x
# define NLSTATE yyprevious=YYNEWLINE
# define BEGIN yybgin = yysvec + 1 +
# define INITIAL 0
# define YYLERR yysvec
# define YYSTATE (yyestate-yysvec-1)
# define YYOPTIM 1
# ifndef YYLMAX 
# define YYLMAX BUFSIZ
# endif 
#ifndef __cplusplus
# define output(c) (void)putc(c,yyout)
#else
# define lex_output(c) (void)putc(c,yyout)
#endif

#if defined(__cplusplus) || defined(__STDC__)

#if defined(__cplusplus)
extern "C" {
#endif
	int yyback(int *, int);
	int yyinput(void);
	int yylook(void);
	void yyoutput(int);
	int yyracc(int);
	int yyreject(void);
	void yyunput(int);
	int yylex(void);
#ifdef YYLEX_E
	void yywoutput(wchar_t);
	wchar_t yywinput(void);
	void yywunput(wchar_t);
#endif
#ifndef yyless
	int yyless(int);
#endif
#ifndef yywrap
	int yywrap(void);
#endif
#ifdef LEXDEBUG
	void allprint(char);
	void sprint(char *);
#endif
#if defined(__cplusplus)
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
	void exit(int);
#ifdef __cplusplus
}
#endif

#endif
# define unput(c) {yytchar= (c);if(yytchar=='\n')yylineno--;*yysptr++=yytchar;}
# define yymore() (yymorfg=1)
#ifndef __cplusplus
# define input() (((yytchar=yysptr>yysbuf?U(*--yysptr):getc(yyin))==10?(yylineno++,yytchar):yytchar)==EOF?0:yytchar)
#else
# define lex_input() (((yytchar=yysptr>yysbuf?U(*--yysptr):getc(yyin))==10?(yylineno++,yytchar):yytchar)==EOF?0:yytchar)
#endif
#define ECHO fprintf(yyout, "%s",yytext)
# define REJECT { nstr = yyreject(); goto yyfussy;}
int yyleng;
#define YYISARRAY
char yytext[YYLMAX];
int yymorfg;
extern char *yysptr, yysbuf[];
int yytchar;
FILE *yyin, *yyout;
extern int yylineno;
struct yysvf { 
	struct yywork *yystoff;
	struct yysvf *yyother;
	int *yystops;};
struct yysvf *yyestate;
extern struct yysvf yysvec[], *yybgin;

# line 3 "scanner.l"
/*
 * CDDL HEADER START
 *
 * The contents of this file are subject to the terms of the
 * Common Development and Distribution License, Version 1.0 only
 * (the "License").  You may not use this file except in compliance
 * with the License.
 *
 * You can obtain a copy of the license at usr/src/OPENSOLARIS.LICENSE
 * or http://www.opensolaris.org/os/licensing.
 * See the License for the specific language governing permissions
 * and limitations under the License.
 *
 * When distributing Covered Code, include this CDDL HEADER in each
 * file and include the License file at usr/src/OPENSOLARIS.LICENSE.
 * If applicable, add the following below this CDDL HEADER, with the
 * fields enclosed by brackets "[]" replaced with your own identifying
 * information: Portions Copyright [yyyy] [name of copyright owner]
 *
 * CDDL HEADER END
 *
 * Copyright 2005 Sun Microsystems, Inc.  All rights reserved.
 * Use is subject to license terms.
 */


# line 28 "scanner.l"
/*	Copyright (c) 1988 AT&T	*/

# line 29 "scanner.l"
/*	  All Rights Reserved  	*/


# line 31 "scanner.l"
/*
 *	cscope - interactive C symbol cross-reference
 *
 *
 *	C symbol scanner
 */
#ident	"@(#)scanner.l	1.2	93/06/07 SMI"
#include "global.h"


# line 40 "scanner.l"
/* the line counting has been moved from character reading for speed */

# line 41 "scanner.l"
/* comments are discarded */
#undef	input
#define	input() \
	((yytchar = (yytchar = yysptr > yysbuf ? \
	    *--yysptr : getc(yyin)) == '/' ? comment() : yytchar) == \
	    EOF ? 0 : toascii(yytchar))
#define	noncommentinput() \
	((yytchar = yysptr > yysbuf ? *--yysptr : getc(yyin)) == \
	    EOF ? 0 : yytchar)
#undef	unput
#define	unput(c) (*yysptr++ = (c))


# line 53 "scanner.l"
/* not a preprocessor line (allow Ingres(TM) "## char var;" lines) */
#define	notpp()	(ppdefine == NO && (*yytext != '#' || yytext[1] == '#'))

#define	IFLEVELINC	5	/* #if nesting level size increment */


# line 58 "scanner.l"
/* keyword text for fast testing of keywords in the scanner */
extern	char	externtext[];
extern	char	typedeftext[];

int	first;	/* buffer index for first char of symbol */
int	last;	/* buffer index for last char of symbol */
int	lineno;	/* symbol line number */

static	BOOL	arraydimension;		/* inside array dimension declaration */
static	BOOL	bplisting;		/* breakpoint listing */
static	int	braces;			/* unmatched left brace count */
static	int	cesudeftoken;		/* class/enum/struct/union definition */
static	BOOL	classdef;		/* c++ class definition */
static	BOOL	elseelif;		/* #else or #elif found */
static	BOOL	esudef;			/* enum/struct/union definition */
static	int	esubraces;		/* outermost enum/struct/union */
					/* brace count */
static	BOOL	externdec;		/* extern declaration */
static	BOOL	fcndef;			/* function definition */
static	BOOL	globalscope;		/* file global scope */
					/* (outside functions) */
static	int	iflevel;		/* #if nesting level */
static	BOOL	initializer;		/* data initializer */
static	int	initializerbraces;	/* data initializer outer brace count */
static	BOOL	lex;			/* lex file */
static	BOOL	localdef;		/* function/block local definition */
static	int	miflevel = IFLEVELINC;	/* maximum #if nesting level */
static	int	*maxifbraces;		/* maximum brace count within #if */
static	int	*preifbraces;		/* brace count before #if */
static	int	parens;			/* unmatched left parenthesis count */
static	BOOL	ppdefine;		/* preprocessor define statement */
static	BOOL	pseudoelif;		/* pseudo-#elif */
static	BOOL	oldtype;		/* next identifier is an old type */
static	BOOL	rules;			/* lex/yacc rules */
static	BOOL	sdl;			/* SDL file */
static	BOOL	structfield;		/* structure field declaration */
static	BOOL	template;		/* function template */
static	int	templateparens;	/* function template outer parentheses count */
static	BOOL	typedefdef;	/* typedef name definition */
static	BOOL	typedefname;	/* typedef name use */
static	int	token;		/* token found */

static	BOOL	asy;			/* assembly file */

void multicharconstant(char terminator);
int do_assembly(int token);
# define SDL 2
# define YYNEWLINE 10
int yylex(){
int nstr; extern int yyprevious;
#ifdef __cplusplus
/* to avoid CC and lint complaining yyfussy not being used ...*/
static int __lex_hack = 0;
if (__lex_hack) goto yyfussy;
#endif
if (!yyin) yyin = stdin; if (!yyout) yyout = stdout;
while((nstr = yylook()) >= 0)
yyfussy: switch(nstr){
case 0:
if(yywrap()) return(0); break;
case 1:

# line 111 "scanner.l"
	{	/* lex/yacc C declarations/definitions */
			globalscope = YES;
			goto more;
			/* NOTREACHED */
		}
break;
case 2:

# line 116 "scanner.l"
	{
			globalscope = NO;
			goto more;
			/* NOTREACHED */
		}
break;
case 3:

# line 121 "scanner.l"
	{	/* lex/yacc rules delimiter */
			braces = 0;
			if (rules == NO) {
				rules = YES;

				/* simulate a yylex() or yyparse() definition */
				(void) strcat(yytext, " /* ");
				first = strlen(yytext);
				if (lex == YES) {
					(void) strcat(yytext, "yylex");
				} else {
					/*
					 * yacc: yyparse implicitly calls yylex
					 */
					char *s = " yylex()";
					char *cp = s + strlen(s);
					while (--cp >= s) {
						unput(*cp);
					}
					(void) strcat(yytext, "yyparse");
				}
				last = strlen(yytext);
				(void) strcat(yytext, " */");
				yyleng = strlen(yytext);
				yymore();
				return (FCNDEF);
			} else {
				rules = NO;
				globalscope = YES;
				last = first;
				yymore();
				return (FCNEND);
			}
			/* NOTREACHED */
		}
break;
case 4:

# line 156 "scanner.l"
{ /* SDL procedure or state */
			braces = 1;
			fcndef = YES;	/* treat as function definition */
			token = FCNDEF;
			globalscope = NO;
			goto findident;
			/* NOTREACHED */
		}
break;
case 5:

# line 164 "scanner.l"
{ /* SDL call or nextstate */
			token = FCNCALL;
			goto findident;	/* treat as function call */
			/* NOTREACHED */
		}
break;
case 6:

# line 169 "scanner.l"
{
			/* end of an SDL procedure or state */
			goto endstate;	/* treat as the end of a function */
			/* NOTREACHED */
		}
break;
case 7:

# line 174 "scanner.l"
	{
			/* count unmatched left braces for fcn def detection */
			++braces;

			/*
			 * mark an untagged enum/struct/union so its beginning
			 * can be found
			 */
			if (cesudeftoken) {
				last = first;
				savesymbol(cesudeftoken);
				cesudeftoken = '\0';
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 8:

# line 190 "scanner.l"
{
			/*
			 * attempt to correct erroneous brace count caused by:
			 *
			 * #if ...
			 * 	... {
			 * #endif
			 * #if ...
			 * 	... {
			 * #endif
			 */
			/* the current #if must not have an #else or #elif */
			if (elseelif == YES) {
				goto endif;
			}
			pseudoelif = YES;
			goto more;
			/* NOTREACHED */
		}
break;
case 9:

# line 209 "scanner.l"
{ /* #if, #ifdef or #ifndef */
			elseelif = NO;
			if (pseudoelif == YES) {
				pseudoelif = NO;
				goto elif;
			}
			/*
			 * make sure there is room for the current brace count
			 */
			if (iflevel == miflevel) {
				miflevel += IFLEVELINC;
				maxifbraces = myrealloc(maxifbraces,
				    miflevel * sizeof (int));
				preifbraces = myrealloc(preifbraces,
				    miflevel * sizeof (int));
			}
			/* push the current brace count */
			preifbraces[iflevel] = braces;
			maxifbraces[iflevel++] = 0;
			goto more;
			/* NOTREACHED */
		}
break;
case 10:

# line 231 "scanner.l"
{ /* #elif or #else */
			elseelif = YES;
		elif:
			if (iflevel > 0) {

				/* save the maximum brace count for this #if */
				if (braces > maxifbraces[iflevel]) {
					maxifbraces[iflevel - 1] = braces;
				}
				/* restore the brace count to before the #if */
				braces = preifbraces[iflevel - 1];
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 11:

# line 246 "scanner.l"
{	/* #endif */
		endif:
			if (iflevel > 0) {

				/* get the maximum brace count for this #if */
				if (braces < maxifbraces[--iflevel]) {
					braces = maxifbraces[iflevel];
				}
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 12:

# line 258 "scanner.l"
	{
			/* could be the last enum member initializer */
			if (braces == initializerbraces) {
				initializerbraces = -1;
				initializer = NO;
			}
			if (--braces <= 0) {
		endstate:
				braces = 0;
				classdef = NO;
			}
			/*
			 * if the end of an outermost enum/struct/union
			 * definition
			 */
			if (esudef == YES && braces == esubraces) {
				esudef = NO;
				esubraces = -1;
				last = first;
				yymore();
				return (ESUEND);
			}
			/* if the end of a function */
			if ((braces == 0 || (braces == 1 && classdef == YES)) &&
			    fcndef == YES) {
				fcndef = NO;
				globalscope = YES;
				last = first;
				yymore();
				return (FCNEND);
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 13:

# line 292 "scanner.l"
	{
			/*
			 * count unmatched left parentheses for function
			 * templates
			 */
			++parens;
			goto more;
			/* NOTREACHED */
		}
break;
case 14:

# line 301 "scanner.l"
	{
			if (--parens <= 0) {
				parens = 0;
			}
			/* if the end of a function template */
			if (parens == templateparens) {
				templateparens = -1;
				template = NO;
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 15:

# line 313 "scanner.l"
	{	/* if a global definition initializer */
			if ((globalscope == YES || localdef == YES) &&
			    notpp()) {
				initializerbraces = braces;
				initializer = YES;
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 16:

# line 322 "scanner.l"
	{	/* if a structure field */
			/* note: a pr header has a colon in the date */
			if (esudef == YES && notpp()) {
				structfield = YES;
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 17:

# line 330 "scanner.l"
	{
			if (braces == initializerbraces) {
				initializerbraces = -1;
				initializer = NO;
			}
			structfield = NO;
			goto more;
			/* NOTREACHED */
		}
break;
case 18:

# line 339 "scanner.l"
	case 19:

# line 340 "scanner.l"
	{
			/* if not in an enum/struct/union declaration */
			if (esudef == NO) {
				externdec = NO;
				typedefdef = NO;
				localdef = NO;
			}
			structfield = NO;
			initializer = NO;
			oldtype = NO;
			goto more;
			/* NOTREACHED */
		}
break;
case 20:

# line 353 "scanner.l"
{

			/* preprocessor macro or constant definition */
			ppdefine = YES;
			token = DEFINE;
			if (compress == YES) {
				/* compress the keyword */
				yytext[0] = '\7';
			}
		findident:
			first = yyleng - 1;
			while (isalnum(yytext[first]) || yytext[first] == '_') {
				--first;
			}
			++first;
			goto iflongline;
			/* NOTREACHED */
		}
break;
case 21:

# line 371 "scanner.l"
{
			/* class definition */
			classdef = YES;
			cesudeftoken = 'c';
			REJECT;
			/* NOTREACHED */
		}
break;
case 22:

# line 378 "scanner.l"
{
			/* enum/struct/union definition */
			esudef = YES;
			if (esubraces < 0) {
				/* if outermost enum/struct/union */
				esubraces = braces;
			}
			cesudeftoken = *(yytext + first);
			goto iflongline;
			/* NOTREACHED */
		}
break;
case 23:

# line 389 "scanner.l"
{

			/*
			 * warning: "if (...)" must not overflow yytext, so
			 * the content of function argument definitions is
			 * restricted, in particular parentheses are
			 * not allowed
			 */

			if (asy) {
				/*
				 * In assembly files, if it looks like
				 * a definition, pass it down as one and we'll
				 * take care of it later.
				 */
				token = FCNDEF;
				goto iflongline;
			}

			/* if a function definition */
			/*
			 * note: "#define a (b) {" and "#if defined(a)\n#"
			 * are not
			 */
			if ((braces == 0 && notpp() && rules == NO) ||
			    (braces == 1 && classdef == YES)) {
				fcndef = YES;
				token = FCNDEF;
				globalscope = NO;
				goto iflongline;
			}
			goto iffcncall;
			/* NOTREACHED */
		}
break;
case 24:

# line 423 "scanner.l"
{
			if (asy) {
				/*
				 * Macro calls can get here if they have
				 * arguments which contain %'s (i.e.,
				 * registers).
				 */
				token = FCNDEF;
				goto iflongline;
			}

			/* if a function call */
		iffcncall:
			if ((fcndef == YES || ppdefine == YES ||
			    rules == YES) && externdec == NO &&
			    (localdef == NO || initializer == YES)) {
				token = FCNCALL;
				goto iflongline;
			}
			if (template == NO && typedefdef == NO) {
				templateparens = parens;
				template = YES;
			}
			token = IDENT;
			goto iflongline;
			/* NOTREACHED */
		}
break;
case 25:

# line 450 "scanner.l"
{	/* prefix increment or decrement */
			token = ASSIGNMENT;
			goto findident;
			/* NOTREACHED */
		}
break;
case 26:

# line 455 "scanner.l"
{	/* postfix increment or decrement */
			token = ASSIGNMENT;
			goto iflongline;
			/* NOTREACHED */
		}
break;
case 27:

# line 460 "scanner.l"
{
			/* indirect assignment or dcl */
			while (!isalnum(yytext[first]) &&
			    yytext[first] != '_') {
				++first;
			}
			goto ident;
			/* NOTREACHED */
		}
break;
case 28:

# line 469 "scanner.l"
{ /* assignment */
			if ((fcndef == YES || ppdefine == YES ||
			    rules == YES) && localdef == NO) {
				token = ASSIGNMENT;
				goto iflongline;
			}
			goto ident;
			/* NOTREACHED */
		}
break;
case 29:

# line 478 "scanner.l"
{	/* possible typedef name use */
			if (notpp() && esudef == NO && fcndef == YES &&
			    typedefdef == NO && parens == 0) {
				char	c, *s = yytext + first - 1;

				while (--s >= yytext && (c = *s) != ';' &&
				    c != '{') {
					if (!isspace(c) && !isalpha(c)) {
						goto nottypedefname;
					}
				}
				typedefname = YES;
			}
		nottypedefname:
			/* skip the global/parameter/local tests */
			token = IDENT;
			goto iflongline;
			/* NOTREACHED */
		}
break;
case 30:

# line 497 "scanner.l"
{
			struct	keystruct *p;
			char	*s;

		ident:	token = IDENT;
			if (notpp() && externdec == NO &&
			    arraydimension == NO && initializer == NO) {

				/* if an enum/struct/union member definition */
				if (esudef == YES) {
					if (structfield == NO) {
						token = MEMBERDEF;
					}
				} else if (typedefdef == YES && oldtype == NO) {
					/* if a typedef name */
					token = TYPEDEF;
				} else if (globalscope == YES &&
				    template == NO && oldtype == NO) {
					/* if a global definition */
					token = GLOBALDEF;
				} else if (fcndef == YES && braces == 0) {
					/* if a function parameter definition */
					token = PARAMETER;
				} else if (localdef == YES) {
					/* if a local definition */
					token = LOCALDEF;
				}
			}
		iflongline:
			/* if a long line */
			if (yyleng > STMTMAX) {
				int	c;

				/* skip to the end of the line */
				warning("line too long");
				while ((c = input()) != LEXEOF) {
					if (c == '\n') {
						unput(c);
						break;
					}
				}
			}
			/* truncate a long symbol */
			if (yyleng - first > PATLEN) {
				warning("symbol too long");
				yyleng = first + PATLEN;
				yytext[yyleng] = '\0';
			}

			yymore();

			if (asy) {
				int t;

				last = yyleng;
				t = do_assembly(token);
				if (t >= 0) {
					token = t;
					return (token);
				}

				goto end;
			}

			/* if a keyword */
			if ((p = lookup(yytext + first)) != NULL) {
				first = yyleng;
				s = p->text;

				/* if an extern declaration */
				if (s == externtext) {
					externdec = YES;
				} else if (s == typedeftext) {
					/* if a typedef name definition */
					typedefdef = YES;
					oldtype = YES;
				} else if (p->type == DECL && fcndef == YES &&
				    typedefdef == NO && parens == 0) {
					/* if a local definition */
					localdef = YES;
				} else if (templateparens == parens &&
				    template == YES) {
					/*
					 * keyword doesn't start a function
					 * template
					 */
					templateparens = -1;
					template = NO;
				} else {
					/*
					 * next identifier after typedef was
					 * a keyword
					 */
					oldtype = NO;
				}
				typedefname = NO;
			} else {	/* identifier */
				last = yyleng;

				/*
				 * if an enum/struct/union keyword preceded
				 * this ident.
				 */
				if (esudef == YES && cesudeftoken) {
					token = cesudeftoken;
					cesudeftoken = '\0';
				} else {
					oldtype = NO;
				}
				/* if a local definition using a typedef name */
				if (typedefname == YES) {
					localdef = YES;
				}
				typedefname = NO;
				return (token);
			}

		end:
			;
		}
break;
case 31:

# line 617 "scanner.l"
	{	/* array dimension (don't worry about subscripts) */
			arraydimension = YES;
			goto more;
			/* NOTREACHED */
		}
break;
case 32:

# line 622 "scanner.l"
	{
			arraydimension = NO;
			goto more;
			/* NOTREACHED */
		}
break;
case 33:

# line 627 "scanner.l"
	{	/* preprocessor statement is continued on next line */
			goto eol;
			/* NOTREACHED */
		}
break;
case 34:

# line 631 "scanner.l"
	{	/* end of the line */
			if (ppdefine == YES) {	/* end of a #define */
				ppdefine = NO;
				(void) yyless(yyleng - 1);	/* rescan \n */
				last = first;
				yymore();
				return (DEFINEEND);
			}
			/*
			 * skip the first 8 columns of a breakpoint listing
			 * line and skip the file path in the page header
			 */
			if (bplisting == YES) {
				int	c, i;

				switch (input()) {
				/* tab and EOF just fall through */
				case ' ':	/* breakpoint number line */
				case '[':
					for (i = 1; i < 8 && input() != LEXEOF;
					    ++i) {
					    /*EMPTY*/
					}
					break;
				case '.':	/* header line */
				case '/':
					/* skip to the end of the line */
					while ((c = input()) != LEXEOF) {
						if (c == '\n') {
							unput(c);
							break;
						}
					}
					break;
				case '\n':	/* empty line */
					unput('\n');
					break;
				}
			}
		eol:
			++yylineno;
			first = 0;
			last = 0;
			if (symbols > 0) {
				return (NEWLINE);
			}
			lineno = yylineno;
		}
break;
case 35:

# line 679 "scanner.l"
	{	/* character constant */
			if (sdl == NO) {
				multicharconstant('\'');
			}
			goto more;
			/* NOTREACHED */
		}
break;
case 36:

# line 686 "scanner.l"
	{	/* string constant */
			multicharconstant('"');
			goto more;
			/* NOTREACHED */
		}
break;
case 37:

# line 691 "scanner.l"
{	/* don't save leading white space */
		}
break;
case 38:

# line 693 "scanner.l"
{ /* #include or Ingres ##include */
			char	*s;

			s = strpbrk(yytext, "\"<");
			incfile(s + 1, *s);
			first = s - yytext;
			last = yyleng;
			if (compress == YES) {
				/* compress the keyword */
				yytext[0] = '\1';
			}
			/*
			 * avoid multicharconstant call triggered by trailing
			 * ", which puts a trailing comment in the database
			 */
			if (*s == '"') {
				int	c;

				while ((c = input()) != LEXEOF) {
					if (c == '"') {
						yytext[yyleng] = '"';
						yytext[++yyleng] = '\0';
						break;
					}
					/* the trailing '"' may be missing */
					if (c == '\n') {
						unput('\n');
						break;
					}
				}
			}
			yymore();
			return (INCLUDE);
			/* NOTREACHED */
		}
break;
case 39:

# line 728 "scanner.l"
{
			ppdefine = YES;
			token = DEFINE;
			goto findident;

			/*NOTREACHED*/
		}
break;
case 40:

# line 735 "scanner.l"
case 41:

# line 736 "scanner.l"
case 42:

# line 737 "scanner.l"
	{	/* punctuation and operators */
		more:	first = yyleng;
			yymore();
		}
break;
case -1:
break;
default:
(void)fprintf(yyout,"bad switch yylook %d",nstr);
} return(0); }
/* end of yylex */

# line 742 "scanner.l"

void
initscanner(char *srcfile)
{
	char	*s;

	if (maxifbraces == NULL) {
		maxifbraces = mymalloc(miflevel * sizeof (int));
		preifbraces = mymalloc(miflevel * sizeof (int));
	}
	first = 0;		/* buffer index for first char of symbol */
	last = 0;		/* buffer index for last char of symbol */
	lineno = 1;		/* symbol line number */
	yylineno = 1;		/* input line number */
	arraydimension = NO;	/* inside array dimension declaration */
	bplisting = NO;		/* breakpoint listing */
	braces = 0;		/* unmatched left brace count */
	cesudeftoken = '\0';	/* class/enum/struct/union definition */
	classdef = NO;		/* c++ class definition */
	elseelif = NO;		/* #else or #elif found */
	esudef = NO;		/* enum/struct/union definition */
	esubraces = -1;		/* outermost enum/struct/union brace count */
	externdec = NO;		/* extern declaration */
	fcndef = NO;		/* function definition */
	globalscope = YES;	/* file global scope (outside functions) */
	iflevel = 0;		/* #if nesting level */
	initializer = NO;	/* data initializer */
	initializerbraces = -1;	/* data initializer outer brace count */
	lex = NO;		/* lex file */
	localdef = NO;		/* function/block local definition */
	parens = 0;		/* unmatched left parenthesis count */
	ppdefine = NO;		/* preprocessor define statement */
	pseudoelif = NO;	/* pseudo-#elif */
	oldtype = NO;		/* next identifier is an old type */
	rules = NO;		/* lex/yacc rules */
	sdl = NO;		/* SDL file */
	structfield = NO;	/* structure field declaration */
	template = NO;		/* function template */
	templateparens = -1;	/* function template outer parentheses count */
	typedefdef = NO;	/* typedef name definition */
	typedefname = NO;	/* typedef name use */
	asy = NO;		/* assembly file */
	BEGIN 0;

	/* if this is not a C file */
	if ((s = strrchr(srcfile, '.')) != NULL) {
		switch (*++s) {	/* this switch saves time on C files */
		case 'b':
			if (strcmp(s, "bp") == 0) {	/* breakpoint listing */
				bplisting = YES;
			}
			break;
		case 'l':
			if (strcmp(s, "l") == 0) {	/* lex */
				lex = YES;
				globalscope = NO;
			}
			break;
		case 'p':
		case 's':
			if (strcmp(s, "pr") == 0 ||
			    strcmp(s, "sd") == 0) {	/* SDL */
				sdl = YES;
				BEGIN SDL;
			} else if (strcmp(s, "s") == 0) {
				asy = YES;
			}
			break;
		case 'y':
			if (strcmp(s, "y") == 0) {	/* yacc */
				globalscope = NO;
			}
			break;
		}
	}
}

int
comment(void)
{
	int	c, lastc;

	do {
		if ((c = getc(yyin)) == '*') {	/* C comment */
			lastc = '\0';
			while ((c = getc(yyin)) != EOF &&
			    (c != '/' || lastc != '*')) { /* fewer '/'s */
				if (c == '\n') {
					++yylineno;
				}
				lastc = c;
			}
			/* return a blank for Reiser cpp token concatenation */
			if ((c = getc(yyin)) == '_' || isalnum(c)) {
				(void) ungetc(c, yyin);
				c = ' ';
				break;
			}
		} else if (c == '/') {		/* C++ comment */
			while ((c = getc(yyin)) != EOF && c != '\n') {
				/*EMPTY*/
			}
			break;
		} else {	/* not a comment */
			(void) ungetc(c, yyin);
			c = '/';
			break;
		}

		/* there may be an immediately following comment */
	} while (c == '/');
	return (c);
}

void
multicharconstant(char terminator)
{
	char	c;

	/* scan until the terminator is found */
	while ((c = yytext[yyleng++] = noncommentinput()) != terminator) {
		switch (c) {
		case '\\':	/* escape character */
			if ((yytext[yyleng++] = noncommentinput()) == '\n') {
				++yylineno;
			}
			break;
		case '\t':	/* tab character */

			/* if not a lex program, continue */
			if (lex == NO) {
				break;
			}
			/* FALLTHROUGH */

		case '\n':	/* illegal character */

			/*
			 * assume the terminator is missing, so put
			 * this character back
			 */
			unput(c);
			yytext[--yyleng] = '\0';
			/* FALLTHROUGH */

		case LEXEOF:	/* end of file */
			return;

		default:
			/* change a control character to a blank */
			if (!isprint(c)) {
				yytext[yyleng - 1] = ' ';
			}
		}
		/* if this token will overflow the line buffer */
		/* note: '\\' may cause yyleng to be > STMTMAX */
		if (yyleng >= STMTMAX) {

			/* truncate the token */
			while ((c = noncommentinput()) != LEXEOF) {
				if (c == terminator) {
					unput(c);
					break;
				} else if (c == '\n') {
					++yylineno;
				}
			}
		}
	}
	yytext[yyleng] = '\0';
}

/*
 * Returns true if the beginning of str matches ident, and the next character
 * is not alphanumeric and not an underscore.
 */
int
identcmp(const char *str, const char *ident)
{
	int n = strlen(ident);

	return (strncmp(str, ident, n) == 0 && !isalnum(str[n]) &&
	    str[n] != '_');
}

/*
 * Here we want to
 *   - Make *ENTRY*() macro invocations into function definitions
 *   - Make SET_SIZE() macro calls into function ends
 *   - Make "call sym" instructions into function calls
 *   - Eliminate C function definitions (since they are for lint, and we want
 *     only one definition for each function)
 */
int
do_assembly(int token)
{
	/* Handle C keywords? */

	switch (token) {

	case FCNDEF:
		/*
		 * We have a symbol that looks like a C function definition or
		 * call.  (Note: That can include assembly instructions with
		 * the right parentheses.)  We want to convert assembly macro
		 * invocations to function calls, and ignore everything else.
		 * Since we technically can't tell the difference, we'll use
		 * an all-caps heuristic.
		 *
		 * ... except for SET_SIZE macros, since they will precede
		 * FUNCEND tokens, which will break code in find.c which
		 * assumes that FUNCEND tokens occur at the beginning of
		 * lines.
		 */
		if (isupper(yytext[first]) && strcmp(yytext, "SET_SIZE") != 0)
			return (FCNCALL);

		/* Don't return a token. */
		return (-1);

	case GLOBALDEF:
	case IDENT:
		/* Macro arguments come down as global variable definitions. */

		if (identcmp(yytext, "ENTRY") ||
		    identcmp(yytext, "ENTRY2") ||
		    identcmp(yytext, "ENTRY_NP") ||
		    identcmp(yytext, "ENTRY_NP2") ||
		    identcmp(yytext, "RTENTRY") ||
		    identcmp(yytext, "ALTENTRY")) {
			/*
			 * Identifiers on lines beginning with *ENTRY* macros
			 * are actually function definitions.
			 */
			return (FCNDEF);
		}

		if (identcmp(yytext, "SET_SIZE")) {
			/*
			 * Identifiers on lines beginning with SET_SIZE are
			 * actually function ends.
			 */
			return (FCNEND);
		}

		if (first != 0 && identcmp(yytext, "call")) {
			/*
			 * Make this a function call.  We exclude first == 0,
			 * because that happens when we're looking at "call"
			 * itself.  (Then we'd get function calls to "call"
			 * everywhere.)
			 */
			return (FCNCALL);
		}

		/* FALLTHROUGH */

	default:
		/* Default to normal behavior. */
		return (token);
	}
}
int yyvstop[] = {
0,

42,
0, 

34,
0, 

36,
42,
0, 

42,
0, 

42,
0, 

35,
42,
0, 

13,
42,
0, 

14,
42,
0, 

42,
0, 

42,
0, 

17,
42,
0, 

42,
0, 

42,
0, 

41,
42,
0, 

16,
42,
0, 

19,
42,
0, 

15,
42,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

31,
42,
0, 

42,
0, 

32,
42,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

7,
42,
0, 

12,
42,
0, 

37,
42,
0, 

42,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

30,
42,
-23,
-24,
-26,
-28,
-29,
0, 

18,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

1,
0, 

2,
0, 

-27,
0, 

41,
0, 

24,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

33,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

37,
0, 

3,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

40,
0, 

40,
0, 

40,
0, 

9,
40,
0, 

40,
0, 

40,
0, 

25,
0, 

29,
0, 

28,
0, 

26,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

9,
40,
0, 

40,
0, 

40,
0, 

27,
0, 

27,
0, 

27,
0, 

23,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-22,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

40,
0, 

10,
40,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

22,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

40,
0, 

11,
40,
-8,
0, 

9,
40,
0, 

40,
0, 

40,
0, 

29,
0, 

5,
0, 

5,
29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

40,
0, 

40,
0, 

40,
0, 

40,
0, 

29,
0, 

5,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

4,
0, 

4,
29,
0, 

40,
0, 

21,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

4,
0, 

20,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

8,
0, 

8,
0, 

38,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

6,
0, 

6,
29,
0, 

30,
-23,
-24,
-26,
-28,
-29,
0, 

6,
0, 

39,
0, 
0};
# define YYTYPE unsigned char
struct yywork { YYTYPE verify, advance; } yycrank[] = {
{ 0,0 },	{ 0,0 },	{ 1,5 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 1,5 },	{ 1,5 },	{ 1,6 },	
{ 0,0 },	{ 0,0 },	{ 1,5 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 32,68 },	{ 32,68 },	
{ 24,63 },	{ 121,139 },	{ 32,68 },	{ 1,7 },	
{ 1,8 },	{ 0,0 },	{ 1,9 },	{ 1,5 },	
{ 1,10 },	{ 1,11 },	{ 1,12 },	{ 1,13 },	
{ 1,14 },	{ 1,15 },	{ 1,16 },	{ 1,17 },	
{ 1,5 },	{ 1,18 },	{ 2,32 },	{ 2,32 },	
{ 40,75 },	{ 0,0 },	{ 32,68 },	{ 0,0 },	
{ 121,139 },	{ 39,75 },	{ 0,0 },	{ 1,19 },	
{ 1,20 },	{ 1,5 },	{ 1,21 },	{ 1,5 },	
{ 33,69 },	{ 14,50 },	{ 1,22 },	{ 16,50 },	
{ 3,10 },	{ 58,92 },	{ 0,0 },	{ 114,0 },	
{ 1,22 },	{ 114,0 },	{ 3,16 },	{ 40,75 },	
{ 3,5 },	{ 0,0 },	{ 40,75 },	{ 2,33 },	
{ 0,0 },	{ 2,10 },	{ 60,93 },	{ 54,87 },	
{ 62,94 },	{ 58,87 },	{ 0,0 },	{ 2,16 },	
{ 3,20 },	{ 2,5 },	{ 34,70 },	{ 36,72 },	
{ 1,23 },	{ 1,24 },	{ 1,25 },	{ 1,5 },	
{ 3,34 },	{ 57,92 },	{ 3,35 },	{ 70,99 },	
{ 1,26 },	{ 2,20 },	{ 1,27 },	{ 35,71 },	
{ 37,73 },	{ 71,100 },	{ 38,74 },	{ 3,36 },	
{ 73,102 },	{ 3,37 },	{ 72,101 },	{ 74,103 },	
{ 3,38 },	{ 99,121 },	{ 100,122 },	{ 57,87 },	
{ 1,28 },	{ 100,123 },	{ 1,29 },	{ 64,95 },	
{ 3,23 },	{ 3,24 },	{ 3,25 },	{ 3,5 },	
{ 1,30 },	{ 1,5 },	{ 1,31 },	{ 42,77 },	
{ 3,26 },	{ 67,98 },	{ 3,27 },	{ 4,32 },	
{ 4,32 },	{ 2,23 },	{ 2,24 },	{ 2,25 },	
{ 2,5 },	{ 26,64 },	{ 27,65 },	{ 28,66 },	
{ 29,67 },	{ 2,26 },	{ 44,80 },	{ 2,27 },	
{ 3,28 },	{ 9,46 },	{ 3,29 },	{ 9,47 },	
{ 40,76 },	{ 43,78 },	{ 44,81 },	{ 43,79 },	
{ 45,82 },	{ 3,5 },	{ 3,31 },	{ 65,96 },	
{ 66,97 },	{ 2,28 },	{ 76,104 },	{ 2,29 },	
{ 4,33 },	{ 77,105 },	{ 4,10 },	{ 79,108 },	
{ 81,111 },	{ 82,112 },	{ 2,5 },	{ 2,31 },	
{ 4,16 },	{ 95,117 },	{ 4,5 },	{ 17,51 },	
{ 17,51 },	{ 17,51 },	{ 17,51 },	{ 17,51 },	
{ 17,51 },	{ 17,51 },	{ 17,51 },	{ 17,51 },	
{ 17,51 },	{ 78,106 },	{ 4,20 },	{ 80,109 },	
{ 96,118 },	{ 97,119 },	{ 98,120 },	{ 101,124 },	
{ 102,125 },	{ 103,126 },	{ 4,34 },	{ 78,107 },	
{ 4,35 },	{ 80,110 },	{ 104,127 },	{ 8,39 },	
{ 105,128 },	{ 106,129 },	{ 107,129 },	{ 108,130 },	
{ 109,131 },	{ 4,36 },	{ 110,109 },	{ 4,37 },	
{ 111,132 },	{ 112,133 },	{ 4,38 },	{ 117,134 },	
{ 118,135 },	{ 118,136 },	{ 119,138 },	{ 120,118 },	
{ 118,136 },	{ 122,140 },	{ 4,23 },	{ 4,24 },	
{ 4,25 },	{ 4,5 },	{ 8,39 },	{ 123,141 },	
{ 124,142 },	{ 8,40 },	{ 4,26 },	{ 125,143 },	
{ 4,27 },	{ 126,144 },	{ 127,145 },	{ 128,146 },	
{ 130,147 },	{ 131,148 },	{ 132,149 },	{ 118,135 },	
{ 133,150 },	{ 138,118 },	{ 140,155 },	{ 141,156 },	
{ 142,157 },	{ 143,158 },	{ 4,28 },	{ 145,160 },	
{ 4,29 },	{ 146,161 },	{ 149,166 },	{ 150,167 },	
{ 155,172 },	{ 156,173 },	{ 157,174 },	{ 4,5 },	
{ 4,31 },	{ 158,175 },	{ 160,178 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 166,182 },	{ 172,187 },	{ 173,188 },	
{ 174,189 },	{ 8,41 },	{ 175,190 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,42 },	{ 8,43 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,44 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,45 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 8,41 },	{ 8,41 },	{ 8,41 },	
{ 8,41 },	{ 13,48 },	{ 134,151 },	{ 144,159 },	
{ 161,179 },	{ 162,162 },	{ 163,163 },	{ 163,163 },	
{ 167,183 },	{ 178,192 },	{ 163,163 },	{ 187,198 },	
{ 188,199 },	{ 189,121 },	{ 118,137 },	{ 169,169 },	
{ 169,169 },	{ 183,183 },	{ 190,144 },	{ 169,169 },	
{ 194,200 },	{ 197,203 },	{ 162,162 },	{ 198,204 },	
{ 13,48 },	{ 134,151 },	{ 144,159 },	{ 161,179 },	
{ 162,162 },	{ 163,163 },	{ 195,162 },	{ 167,183 },	
{ 163,180 },	{ 201,162 },	{ 203,207 },	{ 188,199 },	
{ 204,208 },	{ 207,210 },	{ 169,169 },	{ 208,188 },	
{ 183,183 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 195,162 },	
{ 0,0 },	{ 0,0 },	{ 201,162 },	{ 0,0 },	
{ 0,0 },	{ 195,162 },	{ 0,0 },	{ 0,0 },	
{ 201,162 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 0,0 },	
{ 195,201 },	{ 0,0 },	{ 0,0 },	{ 13,49 },	
{ 0,0 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 13,49 },	
{ 13,49 },	{ 13,49 },	{ 13,49 },	{ 18,51 },	
{ 164,164 },	{ 18,51 },	{ 18,51 },	{ 18,51 },	
{ 18,51 },	{ 18,51 },	{ 18,51 },	{ 18,51 },	
{ 18,51 },	{ 18,51 },	{ 18,51 },	{ 183,197 },	
{ 182,192 },	{ 169,137 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 192,192 },	{ 18,51 },	{ 18,51 },	
{ 18,51 },	{ 18,51 },	{ 18,51 },	{ 18,51 },	
{ 0,0 },	{ 210,211 },	{ 164,181 },	{ 0,0 },	
{ 0,0 },	{ 18,51 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 180,180 },	{ 182,192 },	
{ 0,0 },	{ 182,196 },	{ 18,51 },	{ 164,162 },	
{ 192,192 },	{ 18,51 },	{ 192,196 },	{ 22,52 },	
{ 22,53 },	{ 0,0 },	{ 0,0 },	{ 22,53 },	
{ 210,211 },	{ 0,0 },	{ 18,51 },	{ 18,51 },	
{ 18,51 },	{ 18,51 },	{ 18,51 },	{ 18,51 },	
{ 164,162 },	{ 180,180 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 18,51 },	{ 164,162 },	{ 182,196 },	
{ 0,0 },	{ 0,0 },	{ 22,52 },	{ 0,0 },	
{ 192,196 },	{ 0,0 },	{ 18,51 },	{ 22,54 },	
{ 22,54 },	{ 18,51 },	{ 22,55 },	{ 0,0 },	
{ 22,56 },	{ 22,57 },	{ 0,0 },	{ 22,58 },	
{ 0,0 },	{ 22,54 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 0,0 },	{ 0,0 },	{ 22,60 },	{ 22,61 },	
{ 22,62 },	{ 0,0 },	{ 0,0 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 22,54 },	{ 22,59 },	{ 180,194 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 22,59 },	{ 22,59 },	{ 22,59 },	
{ 22,59 },	{ 0,0 },	{ 22,54 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 41,41 },	{ 0,0 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 41,41 },	{ 41,41 },	
{ 41,41 },	{ 41,41 },	{ 49,83 },	{ 202,0 },	
{ 202,0 },	{ 0,0 },	{ 0,0 },	{ 202,0 },	
{ 0,0 },	{ 49,83 },	{ 49,84 },	{ 49,83 },	
{ 0,0 },	{ 0,0 },	{ 49,83 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 181,181 },	{ 202,0 },	{ 0,0 },	
{ 202,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 49,83 },	
{ 49,83 },	{ 50,50 },	{ 49,83 },	{ 49,83 },	
{ 0,0 },	{ 49,0 },	{ 49,83 },	{ 49,83 },	
{ 49,0 },	{ 49,83 },	{ 49,0 },	{ 49,83 },	
{ 0,0 },	{ 49,49 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 202,0 },	{ 0,0 },	{ 0,0 },	{ 49,83 },	
{ 50,50 },	{ 49,83 },	{ 49,83 },	{ 49,83 },	
{ 181,162 },	{ 0,0 },	{ 49,49 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 49,49 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 181,162 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 181,162 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 0,0 },	
{ 0,0 },	{ 181,195 },	{ 0,0 },	{ 50,85 },	
{ 49,83 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 50,85 },	
{ 50,85 },	{ 50,85 },	{ 50,85 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 52,86 },	{ 0,0 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 52,86 },	{ 52,86 },	
{ 52,86 },	{ 52,86 },	{ 53,53 },	{ 53,53 },	
{ 0,0 },	{ 0,0 },	{ 53,53 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 53,53 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 53,54 },	{ 53,54 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 53,56 },	
{ 53,54 },	{ 0,0 },	{ 53,54 },	{ 0,0 },	
{ 53,54 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 0,0 },	
{ 0,0 },	{ 53,60 },	{ 53,61 },	{ 53,62 },	
{ 0,0 },	{ 0,0 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 53,54 },	
{ 53,86 },	{ 0,0 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 53,86 },	{ 53,86 },	{ 53,86 },	{ 53,86 },	
{ 0,0 },	{ 53,54 },	{ 55,88 },	{ 55,88 },	
{ 0,0 },	{ 0,0 },	{ 55,88 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 55,88 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 55,88 },	
{ 0,0 },	{ 55,89 },	{ 55,90 },	{ 55,88 },	
{ 0,0 },	{ 55,88 },	{ 0,0 },	{ 55,88 },	
{ 0,0 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 55,88 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 0,0 },	{ 55,88 },	{ 0,0 },	
{ 55,88 },	{ 0,0 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 55,88 },	{ 55,88 },	{ 55,88 },	{ 55,88 },	
{ 56,91 },	{ 56,91 },	{ 0,0 },	{ 0,0 },	
{ 56,91 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 56,91 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 56,91 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 56,87 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 56,86 },	{ 0,0 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 56,86 },	{ 56,86 },	
{ 56,86 },	{ 56,86 },	{ 61,87 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 61,87 },	{ 61,87 },	{ 61,87 },	
{ 0,0 },	{ 0,0 },	{ 61,87 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 61,87 },	
{ 61,87 },	{ 0,0 },	{ 61,87 },	{ 61,87 },	
{ 0,0 },	{ 61,87 },	{ 61,87 },	{ 61,87 },	
{ 61,87 },	{ 61,87 },	{ 83,113 },	{ 61,87 },	
{ 0,0 },	{ 61,87 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 83,113 },	{ 83,113 },	{ 83,113 },	
{ 0,0 },	{ 0,0 },	{ 83,113 },	{ 61,87 },	
{ 0,0 },	{ 61,87 },	{ 61,0 },	{ 61,87 },	
{ 0,0 },	{ 0,0 },	{ 61,87 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 61,87 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 83,113 },	
{ 83,113 },	{ 0,0 },	{ 83,113 },	{ 83,113 },	
{ 0,0 },	{ 83,113 },	{ 83,113 },	{ 83,113 },	
{ 83,0 },	{ 83,113 },	{ 83,0 },	{ 83,113 },	
{ 84,114 },	{ 83,113 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 84,114 },	
{ 84,115 },	{ 84,114 },	{ 0,0 },	{ 83,113 },	
{ 84,114 },	{ 83,113 },	{ 83,113 },	{ 83,113 },	
{ 0,0 },	{ 0,0 },	{ 83,113 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 83,113 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 61,87 },	{ 84,114 },	{ 84,114 },	{ 0,0 },	
{ 84,114 },	{ 84,114 },	{ 0,0 },	{ 0,0 },	
{ 84,114 },	{ 84,114 },	{ 84,0 },	{ 84,114 },	
{ 84,0 },	{ 84,114 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 84,114 },	{ 0,0 },	{ 84,114 },	
{ 84,114 },	{ 84,114 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 83,113 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 0,0 },	{ 0,0 },	{ 84,114 },	{ 0,0 },	
{ 85,85 },	{ 0,0 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 85,85 },	{ 85,85 },	{ 85,85 },	{ 85,85 },	
{ 89,89 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 89,89 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 89,88 },	{ 89,89 },	{ 0,0 },	{ 89,89 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 0,0 },	
{ 89,89 },	{ 0,0 },	{ 89,89 },	{ 0,0 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 89,89 },	{ 89,89 },	
{ 89,89 },	{ 89,89 },	{ 90,90 },	{ 90,90 },	
{ 0,0 },	{ 0,0 },	{ 90,90 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 90,90 },	{ 0,0 },	{ 0,0 },	
{ 90,116 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 90,90 },	{ 90,90 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 90,116 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 90,116 },	{ 0,0 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 90,116 },	{ 90,116 },	{ 90,116 },	
{ 90,116 },	{ 91,91 },	{ 91,91 },	{ 0,0 },	
{ 0,0 },	{ 91,91 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 91,91 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 91,91 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 91,86 },	
{ 0,0 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 91,86 },	
{ 91,86 },	{ 91,86 },	{ 91,86 },	{ 115,114 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 115,114 },	{ 115,115 },	
{ 115,114 },	{ 0,0 },	{ 0,0 },	{ 115,114 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 115,114 },	{ 115,114 },	{ 0,0 },	{ 115,114 },	
{ 115,114 },	{ 0,0 },	{ 0,0 },	{ 115,114 },	
{ 115,114 },	{ 115,0 },	{ 115,114 },	{ 115,0 },	
{ 115,114 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 115,114 },	{ 0,0 },	{ 115,114 },	{ 115,114 },	
{ 115,114 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 135,135 },	{ 135,136 },	
{ 0,0 },	{ 0,0 },	{ 135,136 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 135,135 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 135,55 },	{ 0,0 },	{ 0,0 },	
{ 135,57 },	{ 0,0 },	{ 135,58 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 115,114 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 135,152 },	{ 0,0 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,152 },	{ 135,152 },	{ 135,152 },	{ 135,152 },	
{ 135,137 },	{ 136,136 },	{ 136,136 },	{ 0,0 },	
{ 0,0 },	{ 136,136 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 136,136 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 136,152 },	
{ 0,0 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,152 },	
{ 136,152 },	{ 136,152 },	{ 136,152 },	{ 136,137 },	
{ 139,139 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 139,139 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 139,55 },	
{ 0,0 },	{ 139,153 },	{ 139,57 },	{ 0,0 },	
{ 139,58 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 139,154 },	{ 0,0 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 139,154 },	{ 139,154 },	
{ 139,154 },	{ 139,154 },	{ 147,162 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 147,162 },	{ 147,162 },	{ 147,163 },	
{ 0,0 },	{ 0,0 },	{ 147,164 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 147,162 },	
{ 147,162 },	{ 151,151 },	{ 147,162 },	{ 147,162 },	
{ 0,0 },	{ 147,162 },	{ 147,162 },	{ 147,162 },	
{ 147,162 },	{ 147,162 },	{ 0,0 },	{ 147,162 },	
{ 0,0 },	{ 147,165 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 147,162 },	
{ 151,151 },	{ 147,162 },	{ 147,162 },	{ 147,162 },	
{ 0,0 },	{ 0,0 },	{ 147,165 },	{ 0,0 },	
{ 151,55 },	{ 0,0 },	{ 0,0 },	{ 151,57 },	
{ 147,165 },	{ 151,58 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 151,168 },	
{ 147,162 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 151,168 },	
{ 151,168 },	{ 151,168 },	{ 151,168 },	{ 152,169 },	
{ 152,169 },	{ 0,0 },	{ 0,0 },	{ 152,169 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 152,169 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 152,170 },	{ 0,0 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,170 },	{ 152,170 },	{ 152,170 },	
{ 152,170 },	{ 152,137 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 154,171 },	{ 0,0 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 154,171 },	{ 154,171 },	{ 154,171 },	
{ 154,171 },	{ 159,159 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 159,159 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 159,55 },	{ 0,0 },	{ 159,176 },	{ 159,57 },	
{ 0,0 },	{ 159,58 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 159,177 },	
{ 0,0 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 159,177 },	
{ 159,177 },	{ 159,177 },	{ 159,177 },	{ 168,184 },	
{ 168,184 },	{ 0,0 },	{ 0,0 },	{ 168,184 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 168,184 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 168,184 },	{ 168,184 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,184 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 168,185 },	{ 0,0 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,185 },	{ 168,185 },	{ 168,185 },	
{ 168,185 },	{ 168,186 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 177,191 },	{ 0,0 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 177,191 },	{ 177,191 },	{ 177,191 },	
{ 177,191 },	{ 179,179 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 179,179 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 179,193 },	
{ 0,0 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 179,193 },	
{ 179,193 },	{ 179,193 },	{ 179,193 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 184,184 },	{ 0,0 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 184,184 },	{ 184,184 },	
{ 184,184 },	{ 184,184 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 193,193 },	{ 0,0 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 193,193 },	{ 193,193 },	{ 193,193 },	
{ 193,193 },	{ 196,202 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 196,202 },	{ 196,0 },	{ 196,0 },	{ 0,0 },	
{ 0,0 },	{ 196,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 196,0 },	{ 0,0 },	{ 196,0 },	{ 196,202 },	
{ 199,199 },	{ 196,202 },	{ 196,202 },	{ 0,0 },	
{ 196,202 },	{ 196,202 },	{ 196,202 },	{ 196,202 },	
{ 196,202 },	{ 0,0 },	{ 196,202 },	{ 0,0 },	
{ 196,202 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 196,202 },	{ 199,199 },	
{ 196,202 },	{ 196,202 },	{ 196,0 },	{ 0,0 },	
{ 0,0 },	{ 196,202 },	{ 0,0 },	{ 199,55 },	
{ 0,0 },	{ 199,205 },	{ 199,57 },	{ 196,202 },	
{ 199,58 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 199,206 },	{ 196,202 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 199,206 },	{ 199,206 },	
{ 199,206 },	{ 199,206 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 206,209 },	{ 0,0 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 206,209 },	{ 206,209 },	{ 206,209 },	
{ 206,209 },	{ 211,211 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 211,211 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 211,212 },	
{ 0,0 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 211,212 },	
{ 211,212 },	{ 211,212 },	{ 211,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 0,0 },	{ 0,0 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 0,0 },	{ 0,0 },	
{ 0,0 },	{ 0,0 },	{ 212,212 },	{ 0,0 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 212,212 },	{ 212,212 },	
{ 212,212 },	{ 212,212 },	{ 0,0 },	{ 0,0 },	
{ 0,0 } };
struct yysvf yysvec[] = {
{ 0,	0,	0 },
{ yycrank+-1,	0,		0 },	
{ yycrank+-42,	yysvec+1,	0 },	
{ yycrank+-29,	yysvec+1,	0 },	
{ yycrank+-123,	yysvec+1,	0 },	
{ yycrank+0,	0,		yyvstop+1 },
{ yycrank+0,	0,		yyvstop+3 },
{ yycrank+0,	0,		yyvstop+5 },
{ yycrank+186,	0,		yyvstop+8 },
{ yycrank+22,	0,		yyvstop+10 },
{ yycrank+0,	0,		yyvstop+12 },
{ yycrank+0,	0,		yyvstop+15 },
{ yycrank+0,	0,		yyvstop+18 },
{ yycrank+300,	0,		yyvstop+21 },
{ yycrank+22,	0,		yyvstop+23 },
{ yycrank+0,	0,		yyvstop+25 },
{ yycrank+22,	0,		yyvstop+28 },
{ yycrank+123,	0,		yyvstop+30 },
{ yycrank+377,	0,		yyvstop+32 },
{ yycrank+0,	0,		yyvstop+35 },
{ yycrank+0,	0,		yyvstop+38 },
{ yycrank+0,	0,		yyvstop+41 },
{ yycrank+458,	0,		yyvstop+44 },
{ yycrank+0,	0,		yyvstop+52 },
{ yycrank+22,	0,		yyvstop+55 },
{ yycrank+0,	0,		yyvstop+57 },
{ yycrank+29,	yysvec+22,	yyvstop+60 },
{ yycrank+28,	yysvec+22,	yyvstop+68 },
{ yycrank+23,	yysvec+22,	yyvstop+76 },
{ yycrank+30,	yysvec+22,	yyvstop+84 },
{ yycrank+0,	0,		yyvstop+92 },
{ yycrank+0,	0,		yyvstop+95 },
{ yycrank+22,	0,		yyvstop+98 },
{ yycrank+27,	yysvec+9,	yyvstop+101 },
{ yycrank+25,	yysvec+22,	yyvstop+103 },
{ yycrank+25,	yysvec+22,	yyvstop+111 },
{ yycrank+22,	yysvec+22,	yyvstop+119 },
{ yycrank+22,	yysvec+22,	yyvstop+127 },
{ yycrank+22,	yysvec+22,	yyvstop+135 },
{ yycrank+22,	yysvec+8,	0 },	
{ yycrank+43,	0,		yyvstop+143 },
{ yycrank+535,	0,		yyvstop+145 },
{ yycrank+26,	yysvec+41,	yyvstop+147 },
{ yycrank+41,	yysvec+41,	yyvstop+149 },
{ yycrank+40,	yysvec+41,	yyvstop+151 },
{ yycrank+38,	yysvec+41,	yyvstop+153 },
{ yycrank+0,	0,		yyvstop+155 },
{ yycrank+0,	0,		yyvstop+157 },
{ yycrank+0,	yysvec+13,	0 },	
{ yycrank+-657,	0,		yyvstop+159 },
{ yycrank+684,	0,		0 },	
{ yycrank+0,	yysvec+18,	yyvstop+161 },
{ yycrank+759,	yysvec+22,	0 },	
{ yycrank+873,	0,		0 },	
{ yycrank+22,	0,		0 },	
{ yycrank+989,	0,		yyvstop+163 },
{ yycrank+1103,	0,		0 },	
{ yycrank+54,	0,		0 },	
{ yycrank+24,	0,		0 },	
{ yycrank+0,	yysvec+22,	yyvstop+165 },
{ yycrank+22,	0,		0 },	
{ yycrank+-1225,	0,		0 },	
{ yycrank+22,	0,		0 },	
{ yycrank+0,	0,		yyvstop+172 },
{ yycrank+22,	yysvec+22,	yyvstop+174 },
{ yycrank+38,	yysvec+22,	yyvstop+181 },
{ yycrank+42,	yysvec+22,	yyvstop+188 },
{ yycrank+24,	yysvec+22,	yyvstop+195 },
{ yycrank+0,	yysvec+32,	yyvstop+202 },
{ yycrank+0,	0,		yyvstop+204 },
{ yycrank+23,	yysvec+22,	yyvstop+206 },
{ yycrank+37,	yysvec+22,	yyvstop+213 },
{ yycrank+22,	yysvec+22,	yyvstop+220 },
{ yycrank+29,	yysvec+22,	yyvstop+227 },
{ yycrank+46,	yysvec+22,	yyvstop+234 },
{ yycrank+0,	yysvec+40,	0 },	
{ yycrank+48,	0,		0 },	
{ yycrank+59,	yysvec+41,	yyvstop+241 },
{ yycrank+76,	yysvec+41,	yyvstop+243 },
{ yycrank+63,	yysvec+41,	yyvstop+245 },
{ yycrank+83,	yysvec+41,	yyvstop+247 },
{ yycrank+65,	yysvec+41,	yyvstop+250 },
{ yycrank+68,	yysvec+41,	yyvstop+252 },
{ yycrank+-1269,	0,		0 },	
{ yycrank+-1315,	yysvec+83,	0 },	
{ yycrank+1345,	0,		yyvstop+254 },
{ yycrank+0,	0,		yyvstop+256 },
{ yycrank+0,	0,		yyvstop+258 },
{ yycrank+0,	yysvec+55,	0 },	
{ yycrank+1459,	0,		0 },	
{ yycrank+1573,	0,		0 },	
{ yycrank+1688,	0,		0 },	
{ yycrank+0,	0,		yyvstop+260 },
{ yycrank+0,	yysvec+54,	0 },	
{ yycrank+0,	yysvec+54,	0 },	
{ yycrank+54,	yysvec+22,	yyvstop+262 },
{ yycrank+75,	yysvec+22,	yyvstop+269 },
{ yycrank+68,	yysvec+22,	yyvstop+276 },
{ yycrank+75,	yysvec+22,	yyvstop+283 },
{ yycrank+37,	yysvec+22,	yyvstop+290 },
{ yycrank+34,	yysvec+22,	yyvstop+297 },
{ yycrank+103,	yysvec+22,	yyvstop+304 },
{ yycrank+121,	yysvec+22,	yyvstop+311 },
{ yycrank+105,	yysvec+22,	yyvstop+318 },
{ yycrank+95,	0,		0 },	
{ yycrank+91,	yysvec+41,	yyvstop+325 },
{ yycrank+95,	yysvec+41,	yyvstop+327 },
{ yycrank+97,	yysvec+41,	yyvstop+329 },
{ yycrank+94,	yysvec+41,	yyvstop+331 },
{ yycrank+99,	yysvec+41,	yyvstop+333 },
{ yycrank+102,	yysvec+41,	yyvstop+335 },
{ yycrank+96,	yysvec+41,	yyvstop+338 },
{ yycrank+102,	yysvec+41,	yyvstop+340 },
{ yycrank+0,	0,		yyvstop+342 },
{ yycrank+-28,	yysvec+83,	yyvstop+344 },
{ yycrank+-1810,	yysvec+83,	yyvstop+346 },
{ yycrank+0,	0,		yyvstop+348 },
{ yycrank+92,	yysvec+22,	yyvstop+350 },
{ yycrank+199,	yysvec+22,	yyvstop+357 },
{ yycrank+111,	yysvec+22,	yyvstop+365 },
{ yycrank+101,	yysvec+22,	yyvstop+372 },
{ yycrank+24,	yysvec+22,	yyvstop+379 },
{ yycrank+131,	yysvec+22,	yyvstop+386 },
{ yycrank+135,	yysvec+22,	yyvstop+393 },
{ yycrank+137,	yysvec+22,	yyvstop+400 },
{ yycrank+154,	yysvec+22,	yyvstop+407 },
{ yycrank+156,	yysvec+22,	yyvstop+414 },
{ yycrank+118,	0,		0 },	
{ yycrank+117,	yysvec+41,	yyvstop+421 },
{ yycrank+0,	yysvec+41,	yyvstop+423 },
{ yycrank+126,	yysvec+41,	yyvstop+426 },
{ yycrank+127,	yysvec+41,	yyvstop+428 },
{ yycrank+113,	yysvec+41,	yyvstop+430 },
{ yycrank+123,	yysvec+41,	yyvstop+432 },
{ yycrank+301,	yysvec+22,	yyvstop+434 },
{ yycrank+1869,	yysvec+53,	0 },	
{ yycrank+1984,	yysvec+53,	0 },	
{ yycrank+0,	0,		yyvstop+441 },
{ yycrank+117,	yysvec+22,	yyvstop+443 },
{ yycrank+2099,	yysvec+53,	0 },	
{ yycrank+155,	yysvec+22,	yyvstop+450 },
{ yycrank+170,	yysvec+22,	yyvstop+457 },
{ yycrank+152,	yysvec+22,	yyvstop+464 },
{ yycrank+169,	yysvec+22,	yyvstop+471 },
{ yycrank+302,	yysvec+22,	yyvstop+478 },
{ yycrank+122,	0,		0 },	
{ yycrank+140,	yysvec+41,	yyvstop+485 },
{ yycrank+-2221,	0,		yyvstop+487 },
{ yycrank+0,	yysvec+41,	yyvstop+491 },
{ yycrank+142,	yysvec+41,	yyvstop+494 },
{ yycrank+146,	yysvec+41,	yyvstop+496 },
{ yycrank+2248,	yysvec+53,	0 },	
{ yycrank+2362,	0,		yyvstop+498 },
{ yycrank+0,	yysvec+56,	yyvstop+500 },
{ yycrank+2438,	0,		yyvstop+502 },
{ yycrank+177,	yysvec+22,	yyvstop+505 },
{ yycrank+161,	yysvec+22,	yyvstop+512 },
{ yycrank+181,	yysvec+22,	yyvstop+519 },
{ yycrank+164,	yysvec+22,	yyvstop+526 },
{ yycrank+2552,	yysvec+53,	0 },	
{ yycrank+150,	0,		0 },	
{ yycrank+303,	yysvec+41,	yyvstop+533 },
{ yycrank+-265,	yysvec+147,	0 },	
{ yycrank+305,	0,		0 },	
{ yycrank+-415,	yysvec+147,	0 },	
{ yycrank+0,	yysvec+147,	yyvstop+535 },
{ yycrank+176,	yysvec+41,	yyvstop+537 },
{ yycrank+307,	yysvec+41,	yyvstop+539 },
{ yycrank+2666,	0,		yyvstop+541 },
{ yycrank+314,	0,		0 },	
{ yycrank+0,	yysvec+152,	0 },	
{ yycrank+0,	yysvec+154,	yyvstop+543 },
{ yycrank+209,	yysvec+22,	yyvstop+545 },
{ yycrank+210,	yysvec+22,	yyvstop+552 },
{ yycrank+196,	yysvec+22,	yyvstop+559 },
{ yycrank+200,	yysvec+22,	yyvstop+566 },
{ yycrank+0,	yysvec+56,	yyvstop+573 },
{ yycrank+2742,	0,		yyvstop+575 },
{ yycrank+216,	0,		0 },	
{ yycrank+2856,	0,		0 },	
{ yycrank+449,	0,		0 },	
{ yycrank+-672,	yysvec+147,	0 },	
{ yycrank+427,	yysvec+41,	yyvstop+578 },
{ yycrank+316,	0,		0 },	
{ yycrank+2931,	yysvec+168,	0 },	
{ yycrank+0,	yysvec+168,	0 },	
{ yycrank+0,	0,		yyvstop+580 },
{ yycrank+251,	yysvec+22,	yyvstop+582 },
{ yycrank+311,	yysvec+22,	yyvstop+589 },
{ yycrank+252,	yysvec+22,	yyvstop+596 },
{ yycrank+257,	yysvec+22,	yyvstop+603 },
{ yycrank+0,	yysvec+177,	yyvstop+610 },
{ yycrank+432,	0,		0 },	
{ yycrank+3006,	0,		yyvstop+612 },
{ yycrank+226,	0,		0 },	
{ yycrank+-290,	yysvec+147,	0 },	
{ yycrank+-3128,	0,		0 },	
{ yycrank+228,	0,		0 },	
{ yycrank+246,	yysvec+22,	yyvstop+614 },
{ yycrank+3155,	yysvec+53,	0 },	
{ yycrank+0,	0,		yyvstop+621 },
{ yycrank+-293,	yysvec+147,	yyvstop+623 },
{ yycrank+-650,	yysvec+196,	yyvstop+625 },
{ yycrank+245,	0,		0 },	
{ yycrank+262,	yysvec+22,	yyvstop+627 },
{ yycrank+0,	yysvec+56,	yyvstop+634 },
{ yycrank+3230,	0,		yyvstop+636 },
{ yycrank+238,	0,		0 },	
{ yycrank+278,	yysvec+22,	yyvstop+639 },
{ yycrank+0,	yysvec+206,	yyvstop+646 },
{ yycrank+440,	0,		0 },	
{ yycrank+3344,	0,		0 },	
{ yycrank+3419,	0,		yyvstop+648 },
{ 0,	0,	0 } };
struct yywork *yytop = yycrank+3541;
struct yysvf *yybgin = yysvec+1;
char yymatch[] = {
  0,   1,   1,   1,   1,   1,   1,   1, 
  8,   9,  10,   1,   8,  13,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  9,   1,  34,  35,   1,  37,  38,   1, 
 40,  41,  42,  43,  44,  43,  46,  37, 
 48,  48,  48,  48,  48,  48,  48,  48, 
 48,  48,  58,   1,  60,  61,  62,   1, 
  1,  65,  65,  65,  65,  65,  65,  71, 
 71,  71,  71,  71,  65,  71,  71,  71, 
 71,  71,  71,  71,  71,  65,  71,  71, 
 65,  71,  71,  44,   1,  44,  37,  71, 
  1,  65,  65,  65,  65,  65,  65,  71, 
 71,  71,  71,  71,  65,  71,  71,  71, 
 71,  71,  71,  71,  71,  65,  71,  71, 
 65,  71,  71, 123,  37,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
  1,   1,   1,   1,   1,   1,   1,   1, 
0};
char yyextra[] = {
0,0,0,0,0,0,0,0,
1,0,0,0,0,0,0,0,
0,0,0,0,0,0,1,1,
1,0,1,1,1,1,0,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0};
/*
 * CDDL HEADER START
 *
 * The contents of this file are subject to the terms of the
 * Common Development and Distribution License, Version 1.0 only
 * (the "License").  You may not use this file except in compliance
 * with the License.
 *
 * You can obtain a copy of the license at usr/src/OPENSOLARIS.LICENSE
 * or http://www.opensolaris.org/os/licensing.
 * See the License for the specific language governing permissions
 * and limitations under the License.
 *
 * When distributing Covered Code, include this CDDL HEADER in each
 * file and include the License file at usr/src/OPENSOLARIS.LICENSE.
 * If applicable, add the following below this CDDL HEADER, with the
 * fields enclosed by brackets "[]" replaced with your own identifying
 * information: Portions Copyright [yyyy] [name of copyright owner]
 *
 * CDDL HEADER END
 */

/*	Copyright (c) 1989 AT&T	*/
/*	  All Rights Reserved	*/

int yylineno =1;
# define YYU(x) x
# define NLSTATE yyprevious=YYNEWLINE
struct yysvf *yylstate [YYLMAX], **yylsp, **yyolsp;
char yysbuf[YYLMAX];
char *yysptr = yysbuf;
int *yyfnd;
extern struct yysvf *yyestate;
int yyprevious = YYNEWLINE;

int
yylook(void)
{
	struct yysvf *yystate, **lsp;
	struct yywork *yyt;
	struct yysvf *yyz;
	int yych, yyfirst;
	struct yywork *yyr;
# ifdef LEXDEBUG
	int debug;
# endif
	char *yylastch;
	/* start off machines */
# ifdef LEXDEBUG
	debug = 0;
# endif
	yyfirst=1;
	if (!yymorfg)
		yylastch = yytext;
	else {
		yymorfg=0;
		yylastch = yytext+yyleng;
		}
	for(;;){
		lsp = yylstate;
		yyestate = yystate = yybgin;
		if (yyprevious==YYNEWLINE) yystate++;
		for (;;){
# ifdef LEXDEBUG
			if(debug)fprintf(yyout,"state %d\n",yystate-yysvec-1);
# endif
			yyt = yystate->yystoff;
			if(yyt == yycrank && !yyfirst){  /* may not be any transitions */
				yyz = yystate->yyother;
				if(yyz == 0)break;
				if(yyz->yystoff == yycrank)break;
				}
#ifndef __cplusplus
			*yylastch++ = yych = input();
#else
			*yylastch++ = yych = lex_input();
#endif
#ifdef YYISARRAY
			if(yylastch > &yytext[YYLMAX]) {
				fprintf(yyout,"Input string too long, limit %d\n",YYLMAX);
				exit(1);
			}
#else
			if (yylastch >= &yytext[ yytextsz ]) {
				int	x = yylastch - yytext;

				yytextsz += YYTEXTSZINC;
				if (yytext == yy_tbuf) {
				    yytext = (char *) malloc(yytextsz);
				    memcpy(yytext, yy_tbuf, sizeof (yy_tbuf));
				}
				else
				    yytext = (char *) realloc(yytext, yytextsz);
				if (!yytext) {
				    fprintf(yyout,
					"Cannot realloc yytext\n");
				    exit(1);
				}
				yylastch = yytext + x;
			}
#endif
			yyfirst=0;
		tryagain:
# ifdef LEXDEBUG
			if(debug){
				fprintf(yyout,"char ");
				allprint(yych);
				putchar('\n');
				}
# endif
			yyr = yyt;
			if ( (uintptr_t)yyt > (uintptr_t)yycrank){
				yyt = yyr + yych;
				if (yyt <= yytop && yyt->verify+yysvec == yystate){
					if(yyt->advance+yysvec == YYLERR)	/* error transitions */
						{unput(*--yylastch);break;}
					*lsp++ = yystate = yyt->advance+yysvec;
					if(lsp > &yylstate[YYLMAX]) {
						fprintf(yyout,"Input string too long, limit %d\n",YYLMAX);
						exit(1);
					}
					goto contin;
					}
				}
# ifdef YYOPTIM
			else if((uintptr_t)yyt < (uintptr_t)yycrank) {	/* r < yycrank */
				yyt = yyr = yycrank+(yycrank-yyt);
# ifdef LEXDEBUG
				if(debug)fprintf(yyout,"compressed state\n");
# endif
				yyt = yyt + yych;
				if(yyt <= yytop && yyt->verify+yysvec == yystate){
					if(yyt->advance+yysvec == YYLERR)	/* error transitions */
						{unput(*--yylastch);break;}
					*lsp++ = yystate = yyt->advance+yysvec;
					if(lsp > &yylstate[YYLMAX]) {
						fprintf(yyout,"Input string too long, limit %d\n",YYLMAX);
						exit(1);
					}
					goto contin;
					}
				yyt = yyr + YYU(yymatch[yych]);
# ifdef LEXDEBUG
				if(debug){
					fprintf(yyout,"try fall back character ");
					allprint(YYU(yymatch[yych]));
					putchar('\n');
					}
# endif
				if(yyt <= yytop && yyt->verify+yysvec == yystate){
					if(yyt->advance+yysvec == YYLERR)	/* error transition */
						{unput(*--yylastch);break;}
					*lsp++ = yystate = yyt->advance+yysvec;
					if(lsp > &yylstate[YYLMAX]) {
						fprintf(yyout,"Input string too long, limit %d\n",YYLMAX);
						exit(1);
					}
					goto contin;
					}
				}
			if ((yystate = yystate->yyother) && (yyt= yystate->yystoff) != yycrank){
# ifdef LEXDEBUG
				if(debug)fprintf(yyout,"fall back to state %d\n",yystate-yysvec-1);
# endif
				goto tryagain;
				}
# endif
			else
				{unput(*--yylastch);break;}
		contin:
# ifdef LEXDEBUG
			if(debug){
				fprintf(yyout,"state %d char ",yystate-yysvec-1);
				allprint(yych);
				putchar('\n');
				}
# endif
			;
			}
# ifdef LEXDEBUG
		if(debug){
			fprintf(yyout,"stopped at %d with ",*(lsp-1)-yysvec-1);
			allprint(yych);
			putchar('\n');
			}
# endif
		while (lsp-- > yylstate){
			*yylastch-- = 0;
			if (*lsp != 0 && (yyfnd= (*lsp)->yystops) && *yyfnd > 0){
				yyolsp = lsp;
				if(yyextra[*yyfnd]){		/* must backup */
					while(yyback((*lsp)->yystops,-*yyfnd) != 1 && lsp > yylstate){
						lsp--;
						unput(*yylastch--);
						}
					}
				yyprevious = YYU(*yylastch);
				yylsp = lsp;
				yyleng = yylastch-yytext+1;
				yytext[yyleng] = 0;
# ifdef LEXDEBUG
				if(debug){
					fprintf(yyout,"\nmatch ");
					sprint(yytext);
					fprintf(yyout," action %d\n",*yyfnd);
					}
# endif
				return(*yyfnd++);
				}
			unput(*yylastch);
			}
		if (yytext[0] == 0  /* && feof(yyin) */)
			{
			yysptr=yysbuf;
			return(0);
			}
#ifndef __cplusplus
		yyprevious = yytext[0] = input();
		if (yyprevious>0)
			output(yyprevious);
#else
		yyprevious = yytext[0] = lex_input();
		if (yyprevious>0)
			lex_output(yyprevious);
#endif
		yylastch=yytext;
# ifdef LEXDEBUG
		if(debug)putchar('\n');
# endif
		}
}

int yyback(int *p, int m)
{
	if (p==0) return(0);
	while (*p) {
		if (*p++ == m)
			return(1);
	}
	return(0);
}

/* the following are only used in the lex library */
int
yyinput(void)
{
#ifndef __cplusplus
	return(input());
#else
	return(lex_input());
#endif
}

void
yyoutput(int c)
{
#ifndef __cplusplus
	output(c);
#else
	lex_output(c);
#endif
}

void
yyunput(int c)
{
	unput(c);
}
