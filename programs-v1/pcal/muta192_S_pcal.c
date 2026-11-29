void getmmddyy(int *month, int *day, int *year)
{
 time_t clockval;
 struct tm *dateinfo;
 @
return;@

 dateinfo = localtime(&clockval);
 if (month)
  *month = dateinfo->tm_mon + 1;
 if (day)
  *day = dateinfo->tm_mday;
 if (year)
  *year = dateinfo->tm_year;
}