/* write alloc and afree from chapter 5 */
/* untested */

#include <stdio.h>

int getline(char *s, int size);
char *alloc(int n);
void afree(char *p);

int main()
{
	char *p;
	while ((p = alloc(10)) != NULL) {
		if (getline(p, 10) > 0)
			printf("%s", p);
		afree(p);
	}

}

#define MAXALLOC 100

static char allocbuf[MAXALLOC];
static char *allocp = allocbuf;

char *alloc(int n)
{
	if (MAXALLOC - (allocp - allocbuf) >= n) {
		allocp += n;
		return allocp - n;
	} else
		return NULL;
}

void afree(char *p)
{
	if (allocbuf <= p && p < allocbuf + MAXALLOC)
		allocp = p;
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