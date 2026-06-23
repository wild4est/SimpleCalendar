#include "SimpleCalendar.h"

void FillZero(int page[WEEK_COUNT][7]) {
	for (int i = 0; i < WEEK_COUNT; i++) {
		for (int j = 0; j < 7; j++) {
			page[i][j] = 0;
		}
	}
}

void FillPage(int page[WEEK_COUNT][7], int start_wday, int max_mday) {
	int mday_count = 1;
	int start_fill = 0;

	for (int i = 0; i < WEEK_COUNT; i++) {
		for (int j = 0; j < 7; j++) {
			if (mday_count > max_mday) {
				break;
			}
			if ((j < start_wday) && (!start_fill)) {
				continue;
			}
			start_fill = 1;
			page[i][j] = mday_count;
			mday_count++;
		}
		if (mday_count > max_mday) {
			break;
		}
	}
}

void PrintPage(int page[WEEK_COUNT][7], int month, int mday, int year,
	       int shift) {
	char wday_name[7][4] = {"Sun", "Mon", "Tue", "Wed",
				"Thu", "Fri", "Sat"};
	char mon_name[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
				"Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	printf("\n         \e[1;37m%s %d", mon_name[month], (year + 1900));

	printf("\n\e[1;37;45m");
	int start = 7 - shift;
	start = start % 7;
	for (int i = start; i < 7; i++) {
		printf("%s ", wday_name[i]);
	}
	for (int i = 0; i < start; i++) {
		printf("%s ", wday_name[i]);
	}
	printf("\e[0m");

	printf("\n");

	for (int i = 0; i < WEEK_COUNT; i++) {
		printf("\e[1;30;47m");
		if (page[i][0] == 0 && page[i][6] == 0) {
			continue;
		}
		for (int j = 0; j < 7; j++) {
			if (page[i][j] == 0) {
				printf("    ");
				continue;
			}

			if (page[i][j] == mday) {
				printf("\e[1;37;105m%d  \e[1;30;47m",
				       page[i][j]);
			} else {
				printf("%d  ", page[i][j]);
			}
			if (page[i][j] < 10) {
				printf(" ");
			}
		}

		printf("\e[0m\n");
	}
	printf("\e[0m\n");
}

void GetStartPoint(struct tm* local_time, int shift, unsigned int* start_wday) {
	int mday = local_time->tm_mday;
	int wday = local_time->tm_wday + 1;

	// wday = wday % 7 + 1;
	mday = mday % 7;

	if (wday < mday) {
		mday -= (wday + 1);
		wday = 6;
	}

	int swd = wday - mday + shift;
	if (swd < 0) {
		swd = 7 + swd;
	}
	swd = swd % 7;
	*start_wday = swd;
}

void GetCountDaysInMonth(unsigned int month, int year, int* count) {
	if (month % 2 == 0) {
		*count = 31;
	} else {
		*count = 30;
	}

	if (month == 1) {
		if ((year + 1900) % 4 == 0) {
			*count = 29;
		} else {
			*count = 28;
		}
	}
}

