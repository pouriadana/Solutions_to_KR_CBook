/* Exxercise 5-6 
   implement atoi (ch03 version) in pointers */
#include <stdio.h>
#include <ctype.h>
#include "../../getline.h"
#define MAX 1000

int myatoi(char *);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		printf("%d\n", myatoi(line));
	}
}

int myatoi(char *s)
{
	int sign, n;

	while (isspace(*s))
		s++;
	sign = (*s == '-') ? -1 : 1;
	if (*s == '-' || *s == '+')
		s++;
	n = 0;
	while (isdigit(*s))
		n = 10 * n + (*s++ - '0');
	return n * sign;	
}