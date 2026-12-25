/* exercise 1-21 | Chapter 1
   write the entab program. fill spaces with the minimum 
   number of spaces and tabs */

#include <stdio.h>

#define MAX 1000
#define TAB_STOP 8

int getline(char s[], int size);
void entab(char line[], int tab_column);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		entab(line, TAB_STOP);
		printf("%s", line);
	}
}

void copy(char dest[], char src[]);

void entab(char line[], int tab_column)
{
	int i, icopy, i8, i8copy;
	int ibackup, c;
	char linecp[MAX];

	i8 = 1;
	for (i = icopy = 0; line[i]; ) {
		if (line[i] == ' ') {
			i8copy = i8;
			ibackup = i;
			while (i8 <= tab_column && line[i] == ' ')
				i8++, i++;
			if (i8 > tab_column) {
				linecp[icopy++] = '\t';
			} else {
				i8 = i8copy;
				i = ibackup;
			}
		}
		c = linecp[icopy++] = line[i++];
		i8++;
		if (c == '\t')
			i8 = 1;
		if (i8 > tab_column)
			i8 %= tab_column;
	}
	linecp[icopy] = '\0';
	copy(line, linecp);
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

void copy(char dest[], char src[])
{
	while (*dest++ = *src++)
		;
}