/* exercise 3-3 | Chapter 3 
   write expand(s) such that "a-z" expands into abc...xyz 
   such that "--A" expands -...A */

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX 1000

int getline(char s[], int size);
void expand(char []);

int main()
{
   char line[MAX];

   while (getline(line, MAX) > 0) {
      expand(line);
      putchar('\n');
   }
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

void expand(char s[])
{
   int i, start, end;
   void display(char begin, char end);

   for (i = 0; s[i] != '\0'; i++) {
      if (s[i] != '-' || (i == 0 && s[i] == '-'))
         start = s[i];
      if (i > 0 && s[i] == '-' && s[i+1] != '-') {
         end = s[i+1];
         if (end == '\0' || end == '\n')
            display(start, CHAR_MAX-1);
         else 
            display(start, end);
      }
   }
}

void display(char begin, char end)
{
   if (begin > end)
      return;
   else
      while (begin <= end)
         putchar(begin++);
}