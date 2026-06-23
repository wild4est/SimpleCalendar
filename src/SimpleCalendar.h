#include <stdio.h>
#include <time.h>

// Number of weeks in month
#define WEEK_COUNT 6

// Fill array with zeros
void FillZero(int page[WEEK_COUNT][7]);

// Fill page array with numbers of month days
void FillPage(int page[WEEK_COUNT][7], int start_wday, int max_mday);

// Print page
void PrintPage(int page[WEEK_COUNT][7], int month, int mday, int year,
	       int shift);

// Get starting weekday in the month and store it in the start_wday variable
void GetStartPoint(struct tm* local_time, int shift, unsigned int* start_wday);

// Get number of days in the month and store it in the count variable
void GetCountDaysInMonth(unsigned int month, int year, int* count);

