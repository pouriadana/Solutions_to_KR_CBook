/* exercise 20 | Chapter 1
   write the detab program. replace tabs with correct number of 
   spaces. adhere to tab stop */

#include <stdio.h>

#define MAX 1000
#define TAB_STOP 4

int getline(char s[], int size);
int detab(char line[], int tab_column);

int main()
{
	char line[MAX];
	int tabs_replaced;

	tabs_replaced = 0;
	while (getline(line, MAX) > 0) {
		tabs_replaced += detab(line, TAB_STOP);
		printf("%s", line);
	}
	printf("%d tabs replaced\n", tabs_replaced);
}

int getline(char s[], int size)
{
	int i, c;
	for (i = 0; i < size-1 && (c = getchar()) != EOF && c != '\n'; i++)
		s[i] = c;
	if (c == '\n')
		s[i++] = '\n';
	s[i] = '\0';
	return i;
}

void copy(char dest[], char src[]);
int detab(char line[], int tab_column)
{
	int tabs;
	int i, i8;
	int icopy, i8copy;
	char linecp[MAX];

	i8 = 1;
	for (i = icopy = tabs = 0; line[i]; i++) {
		if (line[i] == '\t') {
			tabs++;
			i8copy = i8;
			while (i8copy <= tab_column) {
				linecp[icopy++] = ' ';
				i8copy++;
			}
			i8 = i8copy;
		} else 
			linecp[icopy++] = line[i];
		if (i8 >= tab_column)
			i8 = 1;
		else 
			i8++;
	}
	linecp[icopy] = '\0';
	copy(line, linecp);
	return tabs;
}

void copy(char dest[], char src[])
{
	while (*dest++ = *src++)
		;
}