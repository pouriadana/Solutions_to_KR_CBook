#include <stdio.h>
#include "calc.h"

#define MAXVAL 1000

static int sp = 0;
static double stack[MAXVAL];

void push(double val)
{
	if (sp < MAXVAL)
		stack[sp++] = val;
	else
		printf("error: stack full. can't push %g\n", val);
}

double pop()
{
	if (sp < 0) {
		printf("error: stack empty.\n");
		return 0.0;
	}
	else
		return stack[--sp];
}