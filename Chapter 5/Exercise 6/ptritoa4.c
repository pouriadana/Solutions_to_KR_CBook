/* Exercise 5-6 
   implementing itoa (Chapter 4 version ) in pointers recursively */
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

void myitoa(int n, char *s);
int getline(char s[], int size);

int main()
{
	char line[MAX], out[MAX];
	while (getline(line, MAX) > 0) {
		myitoa(atof(line), out);
		printf("%s\n", out);
	}
}

void myitoa(int n, char *s)
{
	int intlen(int);
	if (n < 0)
		*s++ = '-', n = -n;
		*(s + 1) = '\0';	// string terminator after each last character added
	if (n / 10) {
		myitoa(n / 10, s);
	}
	*(s + intlen(n) - 1) = n % 10 + '0';
	*(s + intlen(n)) = '\0';	// string terminator after each last character added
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

int intlen(int n)
{
	int i;
	for (i = 1; (n /= 10) > 0; i++)
		;
	return i;
}