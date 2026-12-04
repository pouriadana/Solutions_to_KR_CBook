/* Exercise 5-2 - Chapter 5 refit getint to input
  and save floating-point (decimal) values. */

#include <stdio.h>
#include <ctype.h>

int getdouble(double *);

int main()
{
	double vals[20];
	int n;

	for (n = 0; n < 20 && getdouble(&vals[n]) != EOF; n++)
		;
	for (n = 0; n < 20; n++)
		printf("%g\n", vals[n]);
}

int getch(void);
void ungetch(int);

int getdouble(double *pn)
{
	int sign, c, c2, tens;
	double dec;

	while (isspace(c = getch()))
		;
	if (!isdigit(c) && c != EOF && c != '-' && c != '+') {
		ungetch(c);
		return 0;
	}
	sign = (c == '-') ? -1 : 1;
	if (c == '-' || c == '+') {
		c2 = c;
		c = getch();
		if (!isdigit(c) && c != '.') {	// handle -.1 as -0.1
			ungetch(c), ungetch(c2);	// refuse lone '-' or '+' as valid a zero (0)
			return 0;
		}
	}
	for (*pn = 0; isdigit(c); c = getch())
		*pn = 10 * *pn + c - '0';
	if (c == '.')
		c = getch();
	for (dec = 0, tens = 1; isdigit(c); c = getch()) {
		dec = 10 * dec + c - '0';
		tens *= 10;
	}
	dec /= (double)tens;
	*pn = sign * (*pn + dec);
	if (c != EOF)
		ungetch(c);
	return c;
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