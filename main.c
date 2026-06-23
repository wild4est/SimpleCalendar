#include "src/SimpleCalendar.h"

int main(void) {
	time_t now = time(NULL);
	struct tm* local_time = localtime(&now);

	int page[WEEK_COUNT][7];
	FillZero(page);

	int start_wday;
	int shift = 0;
	GetStartPoint(local_time, shift, &start_wday);
	int count_month;
	GetCountDaysInMonth(local_time->tm_mon, local_time->tm_year,
			    &count_month);

	FillPage(page, start_wday, count_month);
	PrintPage(page, local_time->tm_mon, local_time->tm_mday,
		  local_time->tm_year, shift);
	return 0;
}

