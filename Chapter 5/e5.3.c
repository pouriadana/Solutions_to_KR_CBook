/* exxercise 5-3 - Chapter 5 */

#include <stdio.h>
#include <string.h>
#include "../getline.h"

#define MAX 1000

char *mystrcat(char *, char *);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		printf("%s\n", mystrcat(line, " -pouria"));
	}
}

char *mystrcat(char *s, char *t)
{
	char *origin = s;
	while (*s++)
		;
	for (s-- ; (*s++ = *t++); /* EMPTY*/)
		;
	return origin;
}	