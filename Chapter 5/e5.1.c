/* exrcise 5-1 - Chapter 5 
   lone - or + should not be treated as 0 */

#include <stdio.h>
#include <ctype.h>

int getint(int *);

int main()
{
	int vals[20];
	int n;

	for (n = 0; n < 20 && getint(&vals[n]) != EOF; n++)
		;
	for (n = 0; n < 20; n++)
		printf("%d\n", vals[n]);
}

int getch(void);
void ungetch(int);

int getint(int *pn)
{
	int sign, c, c2;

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
		if (!isdigit(c)) {
			ungetch(c), ungetch(c2);
			return 0;
		}
	}
	for (*pn = 0; isdigit(c); c = getch())
		*pn = 10 * *pn + c - '0';
	*pn *= sign;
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