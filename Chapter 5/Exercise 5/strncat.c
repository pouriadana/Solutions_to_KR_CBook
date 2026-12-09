/* exercise 5-5 - Chapter 5
   implementing strncat */

#include <stdio.h>

#define MAX 1000

int getline(char s[], int size);
char *mystrncpy(char *s, char *t, int n);
char *mystrncat(char *s, char *t, int n);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		printf("%s", line);
		mystrncat(line, "abcde", 3);
		printf("%s\n", line);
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

char *mystrncpy(char *s, char *t, int n)
{
	char *origin = s;
	int i;

	for (i = 0; i < n; i++) {
		if (*t == '\0')		// prevent defre. t beyond '\0' character
			*s = '\0';
		else
			*s++ = *t++;
	}
	*s = '\0';
	return origin;
}

char *mystrncat(char *s, char *t, int n)
{
	char *origin = s;
	
	//while (*s != '\0')	// will add t after any whitespace character s may have
	//	s++;
	while (*s != '\n')		// because getline adds the newline from the keyboard into the line string
		s++;
	mystrncpy(s, t, n);
	return origin;
}