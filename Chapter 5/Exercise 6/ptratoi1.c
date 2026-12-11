/* Exercise 5-6 
   atoi with pointers
   Chapter 2 version */
#include <stdio.h>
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
	int n;

	n = 0;
	while (*s >= '0' && *s <= '9' && *s != '\0') {
		n = 10 * n + (*s++ - '0');
	}
	return n;
}