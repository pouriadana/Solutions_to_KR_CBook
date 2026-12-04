/* exercise 4-13 ; Chapter 4;
   write a recursive version of reverse(s) */
#include <stdio.h>

#define MAX 1000

void reverse(char []);
int getline(char s[], int size);

int main()
{
	char line[MAX];

	while (getline(line, MAX) > 0) {
		reverse(line);
		printf("%s\n", line);
	}
}

void reverse(char s[])
{
	void swap(char s[], int p1, int p2);
	static int i = 0;
	static int j = 0;
	if (s[0] == '\0') 
		return;
	if (s[i+1] != '\0') {
		i++;
		reverse(s);
	}
	if (j >= i) {
		j = i = 0;
		return;
	}
	swap(s, j++, i--);
}

void swap(char s[], int p1, int p2)
{
	int temp = s[p1];
	s[p1] = s[p2];
	s[p2] = temp;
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