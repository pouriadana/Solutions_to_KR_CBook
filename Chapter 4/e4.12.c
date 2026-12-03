/* exercise 4-12 - Chapter 4
   implement itoa recursively using ideas from recursive printd */

#include <stdio.h>
#define MAX 1000


void itoa(int n, char []);

int main()
{
	char anumber[MAX];
	int i = 1923310123;
	itoa(i, anumber);
	printf("%s\n", anumber);
}

void itoa(int n, char s[])
{
	static int i = 0;
	if (n < 0) {
		s[i+1] = '\0';
		s[i++] = '-';
		n = -n;
	}
	if (n / 10) {
		itoa(n / 10, s);
	}
	s[i+1] = '\0';
	s[i++] = n % 10 + '0';
	
}