/* Exercise 5-5 | Chapter 5
   implementing strncmp */

#include <stdio.h>

#define MAX 1000

int getline(char s[], int size);
int mystrncmp(char *s, char *t, int n);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		int q = mystrncmp(line, "_for_test\n", 4);
		if (q == 0)
			printf("Equal\n");
		else if (q > 0)
			printf("input comes after/is greater\n");
		else 
			printf("input comes before/is smaller\n");
	}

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

int mystrncmp(char *s, char *t, int n)
{
	int i;

	for (i = 0; i < n; i++)
		if (*s++ != *t++)
			break;
	return i == n ? 0 : *--s - *--t;	// (*--s == *(--s))
}