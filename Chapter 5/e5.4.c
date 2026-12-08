/* exercise 5-3 Chapter 5 
   strend returns 1 if f(s, t) t happens at the end of s
   where both t, s are strings */
#include <stdio.h>
#include <string.h>
#include "../getline.h"

#define MAX 1000

int mystrend(char *, char *);

int main()
{
	char line[MAX];
	while (getline(line, MAX) > 0) {
		if (mystrend(line, "tion\n"))
			printf("OK\n");
	}
}

int mystrend(char *s, char *t)
{
	char *ogs = s;
	char *ogt = t;	// origin for t
	
	while (*s != '\0')
		s++;
	while (*t != '\0')
		t++;
	while (*s == *t)
		if (t == ogt)
			return 1;
		else if (s == ogs)
			return 0;
		else 
			s--, t--;
	return 0;
}