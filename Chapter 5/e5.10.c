/* exercise 5-10
   write expr program that accepts RPN expressions as arguments
   expr 2 3 4 + *
   = 20 */

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

void push(double);
double pop(void);

int main(int argc, char *argv[])
{
	double c, c2;

	while (--argc > 0 && *++argv) {
		if (isdigit(**argv) || ((**argv == '-' || **argv == '+') && isdigit((*argv)[1])) ) {
			//printf("pushing %s as %g\n", *argv, atof(*argv));
			push(atof(*argv));
		} else {
			switch (**argv) {	// = argv[i][0]; first character of an string;
			case '+':
				//printf("addition op\n");
				push(pop() + pop());
				break;
			case '-':
				c2 = pop();
				push(pop() - c2);
				break;
			case '*':
				push(pop() * pop());
				break;
			case '/':
				c2 = pop();
				if (c2 == 0) {
					printf("division by zero is undefined\n");
					return 1;
				} else 
					push(pop() / c2);
				break;
			default:
				printf("unknown operator...\n");
			}
		}
	}
	if (argc == 0)
		printf("%g\n", pop());
}

#define ST_MAX 100

static double stack[ST_MAX];
static double *sp = stack;
void push(double v)
{
	if (sp - stack == 100) {
		printf("error: stack is full\n");
	} else
		*sp++ = v;
}

double pop(void)
{
	if (sp == stack) {
		printf("stack empty\n");
		return 0;
	} else 
		return *--sp;
}