/* Exercise 5-6 
   Program strindex (Chapter 4) in pointers */

#include <stdio.h>
#include <string.h>

int getline(char *s, int size);

#define MAX 1000

int strindex(char *s, char *t);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		printf("Found %s at location %d\n", "sad", strindex(line, "sad"));
	}
}

int strindex(char *s, char *t)
{
	char *origin = s;
	char *torigin = t;
	for (; *s != '\0'; s++) {
		for (char *scopy = s; *t != '\0' && *scopy == *t; scopy++, t++) {
			;
		}
		if (t != torigin && *t == '\0')
			return s - origin;
		else
			t = torigin;
	}
	return -1;
}

int getline(char *s, int size)
{
	int c;
	//int i;
	char *origin = s;

	//i = 0;
	while (--size > 0 && (c = getchar()) != EOF && c != '\n')
		*s++ = c;
	if (c == '\n')
		*s++ = '\n';
	*s = '\0';
	return s - origin;
}