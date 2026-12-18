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

#define MIN_PRN_CHAR ' '
#define MAX_PRN_CHAR '~'

void expand(char s[])
{
   int i, start, end;
   void display(char begin, char end);

   start = -1;    // deal with "-a"
   for (i = 0; s[i] != '\0'; i++) {
      if (s[i] != '-' || (s[i] == '-' && s[i+1] == '-'))
         start = s[i];
      if (s[i] == '-' && s[i+1] != '-') {
         if (start == -1)
            start = MIN_PRN_CHAR;
         end = s[i+1];
         if (end == '\0' || end == '\n')
            display(start, MAX_PRN_CHAR);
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