#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

long tloc;
struct tm *ts;

void missing(void);

int incrdate(int argc, char **argv)
{
	static char *unit[] = {
		"sec", "min", "hour", "day", "week", "mon", "year", ""
	};

	static int conv[] = {
		1, 60, 3600, 86400, 604800, 0, 0
	};

	int i;
	double value;
	long total;
	double monthincr = 0.0, yearincr = 0.0;

	tloc = atol(argv[1]);
	argc--;
	argv++;
	argc--;
	argv++;
	value = 0.0;
	total = 0;

	while (argc &&
	       ((**argv == '.') ||
		(**argv == '-') ||
		(**argv == '+') || (**argv >= '0' && **argv <= '9'))) {
		value = atof(argv[0]);

		argv++;
		argc--;
		if (argc == 0)
			missing();
		else {
			for (i = 0; (i < 7) &&
			     (0 != strncmp(argv[0], unit[i], strlen(unit[i])));)
				i++;
			if (i == 7)
				missing();
			else {
				argv++;
				argc--;
				if (i < 5)
					value *= conv[i];
				if (i == 5)
					monthincr += value;
				if (i == 6)
					yearincr += value;
			}
		}

		total += (long)value;
	}

	tloc += total;
	ts = localtime(&tloc);
	ts->tm_mon += (int)monthincr;
	ts->tm_year += (int)yearincr;

	return 0;
}

void missing(void)
{
	fprintf(stderr, "date+: missing unit\n");
	exit(1);
}

int printdate(int argc, char **argv)
{
	char *format;

	static char *month[] = {
		"Jan", "Feb", "Mar", "Apr", "May", "Jun",
		"Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
	};

	static char *day[] = {
		"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
	};

	if (argc == 0) {
		argv[0] = "%H:%M %h %d";
		argc++;
	}

	while (argc > 0) {
		format = argv[0];

		while (*format) {
			if (*format != '%')
				putchar(*format);
			else if (format[1])
				switch (*++format) {
				case 'n':
					putchar('\n');
					break;
				case 't':
					putchar('\t');
					break;
				case 'S':
					printf("%02d", ts->tm_sec);
					break;
				case 'Z':
					printf("%ld", tloc);
					break;
				case 'M':
					printf("%02d", ts->tm_min);
					break;
				case 'H':
					printf("%02d", ts->tm_hour);
					break;
				case 'T':
					printf("%02d:%02d:%02d",
					       ts->tm_hour, ts->tm_min,
					       ts->tm_sec);
					break;
				case 'd':
					printf("%02d", ts->tm_mday);
					break;
				case 'm':
					printf("%02d", ts->tm_mon + 1);
					break;
				case 'h':
					printf("%s", month[ts->tm_mon]);
					break;
				case 'y':
					printf("%02d", ts->tm_year);
					break;
				case 'w':
					printf("%1d", ts->tm_wday);
					break;
				case 'a':
					printf("%s", day[ts->tm_wday]);
					break;
				case 'D':
					printf("%02d/%02d/%02d",
					       ts->tm_mon + 1, ts->tm_mday,
					       ts->tm_year);
					break;
				case 'j':
					printf("%d", ts->tm_yday);
					break;

				default:
					fprintf(stderr,
						"date+: Bad format character: '%c'\n",
						*format);
					exit(1);
				}

			format++;
		}
		argc--;
		argv++;
		if (argc > 0)
			putchar(' ');
	}

	putchar('\n');
	return 0;
}

/* ---- merge shim: declarations the original main()/driver.c rely on but programs-c99-clean no longer defines ---- */
int argc;   /* from original date-plus.c: global argument passing used by main()/driver.c */
char **argv;

/* ---- main() kept verbatim from the original Delamaro program (date-plus.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
void driver(int tc_number, int Argc, char *Argv[]);
int main(int Argc, char *Argv[]) {
	
    if ( Argc > 1 && strcmp("-", Argv[1]) == 0 )
    {

        driver(atoi(argv[2]), Argc, Argv);
    }
    else
    {
        driver(0, Argc, Argv);
    }

}
