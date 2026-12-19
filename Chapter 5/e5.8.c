/* exercise 5-8 | Chapter 5
   add error handling to day_of_year & day_of_month functions */

#include <stdio.h>
#include <stdlib.h>
#include "../getline.h"

#define MAX 1000
#define VALUES 3
#define YEAR 0
#define MONTH 1
#define DAY 2

int day_of_year(int year, int m, int d);
void day_of_month(int year, int days,  int *m, int *d);

int main()
{
	char line[MAX];
	int year, month, day, days, values[VALUES];

	year = month = day = days = 0;
	printf("Enter year and total days: \n");
	getline(line, MAX);
	year = atoi(line);
	getline(line, MAX);
	days = atoi(line);
	day_of_month(year, days, &month, &day);
	printf("day %d of month %d of year %d\n", day, month, year);

	printf("Enter year, month and day: \n");
	getline(line, MAX);
	year = atoi(line);
	getline(line, MAX);
	month = atoi(line);
	getline(line, MAX);
	day = atoi(line);
	printf("day of the year: %d\n", day_of_year(year, month, day));

	/*int i;
	for (i = 0; i < VALUES; i++) {
		switch (i) {
		case YEAR:
			printf("year: ");
			break;
		case MONTH:
			printf("month: ");
			break;
		case DAY:
			printf("day: ");
			break;
		default:
			break;
		}
		if (getline(line, MAX) <= 0)
			return 1;
		values[i] = atoi(line);
	}
	printf("day of the year is %d\n", days = day_of_year(values[YEAR], values[MONTH], values[DAY]));
	values[MONTH] = 0;
	values[DAY] = 0;
	day_of_month(values[YEAR], days, &values[MONTH], &values[DAY]);
	printf("day %d of month %d of year %d", values[DAY], values[MONTH], values[YEAR]);*/
}

static char daytab[][13] = {
	{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
	{0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};

int day_of_year(int year, int m, int d)
{
	int leap, i, day;

	if (year < 1 || !(m > 0 && m < 13) || !(d > 0 && d < 32)) {
		printf("Illegal value\n");
		return -1;
	}

	leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
	if (d > daytab[leap][m]) {
		printf("Illegal value for february. %d is not a leap year\n", year);
		return -1;
	}
	day = 0;
	for (i = 1; i < m; i++) {
		day += daytab[leap][i];
	}
	return day + d;
}

void day_of_month(int year, int days, int *m, int *d)
{
	int leap, i;

	if (year < 1 || days < 1 || days > 365) {
		printf("Illegal values\n");
		*m = *d = -1;
		return;
	}
	leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
	for (i = 1; days > daytab[leap][i]; i++) {
		days -= daytab[leap][i];
	}
	*m = i;
	*d = days;
}