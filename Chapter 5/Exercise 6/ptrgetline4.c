/* Exercise 5-6  | Chapter 5 
   Implement getline (Chapter 4 ver.) in pointers */
#include <stdio.h>

#define MAX 1000

int getline(char *s, int size);

int main()
{
	char line[MAX];

	while (getline(line, MAX))
		printf(">%s\n", line);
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