/* exercise 4-3 - CHhapter 4 */

#include <stdio.h>
#include <stdlib.h>		// atof()
#include <ctype.h>		// isdigit(), isalpha()
#include <math.h>		// sin(), pow(), exp()
#include <string.h>		// strlen()

#define MAXLINE 1000		// the length of character in a line
#define MAXOP 100	// maximum length of the operator or operant
#define MAXVAL 1000	// maximum number of elements in the variable declaration array
#define NUMBER '0'
#define PRINT ':'
#define DUPLICATE '#'
#define SWAP '&'
#define CLEAR '!'
#define SIN '1'
#define POW '2'
#define EXP '3'
#define SVAR '4'	// single-letter variable
#define ASGN '='	// assign command
#define DECL '5'
#define UNDECL '6'

int getline(char line[], int size);
int getop(char s[], char line[]);
void push(double val);
double pop(void);
void ptop(void);
void swap(void);
void clear(void);
void varpush(char);
char varpop(void);
char poptype(void);
void pushtype(char);

/* global variables */
char LVAR = 'z';
int linep = 0;		// points to an element in line. preserves position for getting operand/operator

int main()
{
	char line[MAXLINE];
	char op[MAXOP];		// holds operand or operator
	char var;
	int vardecl[26];
	double varvalues[26];
	int type;
	double op1, op2;

	int i;
	for (i = 0; i < 26; i++) {
		vardecl[i] = UNDECL;
		varvalues[i] = 0;
	}
	vardecl[25] = DECL;		// 'z' is the designated variable to hold the last value printed

	while (getline(line, MAXLINE) > 0) {
		while((type = getop(op, line)) != '\0') {
			switch(type) {
			case NUMBER:
				push(atof(op));
				break;
			case SVAR:
				if (op[0] == LVAR) {
					push(varvalues[LVAR - 'a']);
					break;
				}
				varpush(op[0]);
				if (vardecl[op[0] - 'a'] == DECL)
					push(varvalues[op[0] - 'a']);
				break;
			case ASGN:
				op2 = pop();
				var = varpop();
				varvalues[var - 'a'] = op2;
				vardecl[var - 'a'] = DECL;
				push(op2);
				break;
			case '+':
				push(pop() + pop());
				break;
			case '-':
				op2 = pop();
				push(pop() - op2);
				break;
			case '*':
				push(pop() * pop());
				break;
			case '/':
				op2 = pop();
				if (op2 != 0.0)
					push(pop() / op2);
				else
					printf("error: division by zero detected\n");
				break;
			case '%':
				op2 = pop();
				if ((int)op2 != 0.0)
					push((int)pop() % (int)op2);
				else
					printf("error: division by zero over modulo\n");
				break;
			case PRINT:
				ptop();
				break;
			case DUPLICATE:
				op2 = pop();
				push(op2);
				push(op2);
				break;
			case SWAP:
				swap();
				break;
			case CLEAR:
				clear();
				break;
			case SIN:
				push(sin(pop()));
				break;
			case POW:
				op2 = pop();
				push(pow(pop(), op2));
				break;
			case EXP:
				push(exp(pop()));
				break;
			case '\n':
				printf("\t%g\n", varvalues[LVAR - 'a'] = pop());
				break;
			default:
				printf("Unrecognized token\n");
				break;
			}
		}
		linep = 0;
	}
}		

#define MAXVAL 1000

int sp = 0;
int vsp = 0;
double stack[MAXVAL];
char   vstack[MAXVAL];	// holds single-letter variables in itself

void push(double val)
{
	if (sp < MAXVAL)
		stack[sp++] = val;
	else
		printf("error: stack full. can't push %g\n", val);
}

double pop()
{
	if (sp > 0)
		return stack[--sp];
	else {
		printf("error: stack empty.\n");
		return 0.0;
	}
		
}

void ptop(void)
{
	if (sp > 0)	
		printf("\t%g\n", stack[sp-1]);
	else
		printf("\tstack is empty. nothing to display.\n");
}

void swap(void)
{
	double x, y;
	if (sp > 1) {
		x = pop();
		y = pop();
		push(x);
		push(y);
	}
	else
		printf("error: swap can't operate on 1 or fewer elements.\n");
}

void clear(void)
{
	sp = 0;
}

char varpop(void)
{
	if (vsp > 0)
		return vstack[--vsp];
	else {
		printf("error: variable stack empty\n");
		return ' ';
	}
}

void varpush(char c)
{
	if (vsp < MAXVAL)
		vstack[vsp++] = c;
	else
		printf("error: variable stack empty\n");
}

char tstack[MAXVAL];
int tpos = 0;

void pushtype(char type)
{
	if (tpos < MAXVAL)
		tstack[tpos++] = type;
	else
		printf("error: type stack is full\n");
}

char poptype(void)
{
	if (tpos > 0)
		return tstack[--tpos];
	else {
		printf("error: stack is empty\n");
		return ' ';
	}
}

int getch();
void ungetch(int);
const char strsin[] = "sin";
const char strpow[] = "pow";
const char strexp[] = "exp";
int isstreq(const char [], const char []);

int getop(char s[], char line[])
{
	int i, c, c2;

	while ((s[0] = c = line[linep++]) == ' ' || c == '\t')
		;
	s[1] = '\0';
	i = 0;
	if (isalpha(c)) {
		while (isalpha(s[++i] = c = line[linep++]))
			;
		s[i] = '\0';
		if (c != EOF)
			linep--;
		if (strlen(s) == 1)		/* handle single letter variable */
			return SVAR;
		if (isstreq(s, strsin))
			return SIN;
		else if (isstreq(s, strpow))
			return POW;
		else if (isstreq(s, strexp))
			return EXP;
		else
			return s[i-1];
	}
	if (c == '-' || c == '+')		/* collect negative or positive numbers with unary '-', '+' */
		if (isdigit(c2 = line[linep++]) || c2 == '.') {
			s[++i] = c2;
			c = c2;
		}
		else
			linep--;
	if (!isdigit(c) && c != '.')
		return c;		/* not a number */
	if (isdigit(c))		/* collect the integer part */
		while (isdigit(s[++i] = c = line[linep++]))
			;
	if (c == '.')		/* collect the fractional part */
		while (isdigit(s[++i] = c = line[linep++]))
			;
	s[i] = '\0';		// i always refers to the last read character in the array
	if (c != EOF)		// if EOF is pushed back, next call will return EOF (in case of an array buffer)
		linep--;
	return NUMBER;
}

#define BUFFSIZE 100

char buffer[BUFFSIZE];
int bufp = 0;		/* next free position in buf */

int getch(void)		/* get a (possibly pushed back) character */
{
	if (bufp <= 0)
		return getchar();
	else
		return buffer[--bufp];
}

void ungetch(int c)
{
	if (bufp >= BUFFSIZE)
		printf("ungetch: too many characters\n");
	else
		buffer[bufp++] = c;
}

int isstreq(const char s[], const char t[])
{
	int i;
	for (i = 0; s[i] != '\0' && t[i] != '\0' && s[i] == t[i]; i++)
		;
	return (strlen(s) == i) ? 1 : 0;
}

int getline(char line[], int size)
{
	int i, c;

	for (i = 0; i < size-1 && (c = getchar()) != EOF && c != '\n'; ++i)
		line[i] = c;
	if (c == '\n')
		line[i++] = c;
	line[i] = '\0';
	return i;
}