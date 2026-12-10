/* Exercise 5-6  | Chapter 5 
   Implement getline (Chapter 1 ver.) in pointers */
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
	int i, c;
	for (i = 0; i < size-1 && (c = getchar()) != EOF && c != '\n'; i++)
		*(s + i) = c;
	if (c == '\n')
		*(s + i++) = '\n';
	*(s + i) = '\0';
	return i;
}