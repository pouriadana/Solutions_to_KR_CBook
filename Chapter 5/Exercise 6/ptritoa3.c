/* Exercise 5-6
   Implementing itoa (ch03 version) in pointers */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int getline(char line[], int size);

#define MAX 1000

void myitoa(int n, char *);

int main()
{
	char in[MAX], out[MAX];

	while (getline(in, MAX) > 0) {
		myitoa(atof(in), out);
		printf("%s\n", out);
	}
}

void myitoa(int n, char *s)
{
	int sign;
	void reverse(char *);
	char *origin = s;

	if ((sign = n) < 0)
		n = -n;

	do {
		*s++ = n % 10 + '0';
	} while(n /= 10);
	if (sign < 0)
		*s++ = '-';
	*s = '\0';
	reverse(origin);
}

void reverse(char *s)
{
	char t;
	for (char *endptr = (s + strlen(s) - 1); s < endptr && *s != '\0'; s++, endptr--) {
		t = *s;
		*s = *endptr;
		*endptr = t;
	}
}

int getline(char s[], int size)
{
	int i, c;
	for (i = 0; i < size-1 && (c = getchar()) != EOF && c != '\n'; i++)
		s[i] = c;
	if (c == '\n')
		s[i++] = '\n';
	s[i] = '\0';
	return i;
}