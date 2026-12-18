/* Book's program from section 5.6 
   read lines and sort them 
   pass one massive array from main to readlines ...
   instead of calling alloc */
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAXLINES 1000
#define MAXLEN 1000

char *lineptr[MAXLINES];

int readlines(char *lines[], char uniform[], int nlines);
void writelines(char *lines[], int nlines);

int main()
{
	int nlines;
	char *lines[MAXLINES];
	char uniform[MAXLINES * MAXLEN];
	void qsort(char *lines[], int left, int right);

	clock_t te, ts = clock();	/* time-end; time-start*/
	if ((nlines = readlines(lines, uniform, MAXLINES)) >= 0) {
		qsort(lines, 0, nlines-1);
		writelines(lines, nlines);
		te = clock();
		printf("elapsed: %gms", 1000.0 * (te - ts)/(double)CLOCKS_PER_SEC);
		return 0;
	} else {
		printf("input too big to sort\n");
		return 1;
	}
}

#define MAXLEN 1000 /* maximum length of a line */
int getline(char * , int);
char *alloc(int n);

int readlines(char *lines[], char uniform[], int maxlines)
{
	int nlines, len;
	char *p, line[MAXLEN];
	
	nlines = 0;
	p = uniform;
	while ((len = getline(line, MAXLEN)) > 0) {
		if (nlines >= maxlines)
			return -1;
		else {
			line[len-1] = '\0';		// remove newline; wastes one cell
			strcpy(p, line);	
			lines[nlines++] = p;
			p += len;			// ready for copying the next line
		}
	}
	return nlines;
}

void writelines(char *lines[], int maxlines)
{
	int i;

	for (i = 0; i < maxlines; i++)
		printf("%s\n", lines[i]);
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

#define MAXALLOC 10000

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

void qsort(char *lines[], int left, int right)
{
	int last, i;
	void swap(char *lines[], int p1, int p2);
	if (left >= right)		// no sorting is necessary if array hold less than 2 elements
		return;
	swap(lines, left, (left+right)/2);
	last = left;
	for (i = last+1; i <= right; i++) {
		if (strcmp(lines[left], lines[i]) > 0) {
			swap(lines, ++last, i);
		}
	}
	swap(lines, left, last);
	qsort(lines, left, last-1);
	qsort(lines, last+1, right);
}

void swap(char *lines[], int p1, int p2)
{
	char *t;
	t = *(lines + p1);
	*(lines + p1) = *(lines + p2);
	*(lines + p2) = t;
}