/* exercise 4-12 - Chapter 4
   implement itoa recursively using ideas from recursive printd */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 1000


void myitoa(int n, char []);
int getline(char s[], int size);

int main()
{
	char anumber[MAX];
	char line[MAX];

	while (getline(line, MAX) > 0) {
		myitoa(atoi(line), anumber);
		printf("%s\t%s\n", line, anumber);
	}
	int i = 1923310123;
	myitoa(i, anumber);
	printf("%s\n", anumber);
}

/* this function is worthless
   only the first call works, as the static variable for 
   indexing will not reset to 0 after function returns to
   the original, non-itoa caller and subsequent calls simply write
   or append to the end of the current string */
void myitoa(int n, char s[])
{
	static int i = 0;
	if (n < 0) {
		s[i+1] = '\0';
		s[i++] = '-';
		n = -n;
	}
	if (n / 10) {
		myitoa(n / 10, s);
	}
	s[i+1] = '\0';
	s[i++] = n % 10 + '0';
}

int getline(char s[], int size)
{
	int i, c;
	for (i = 0; (c = getchar()) != EOF && c != '\n'; i++)
		s[i] = c;
	if (c == '\n')
		s[i++] = '\n';
	s[i] = '\0';
	return i;
}