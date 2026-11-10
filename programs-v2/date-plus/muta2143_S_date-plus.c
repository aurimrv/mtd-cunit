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
    @
UTRAP_ON_STAT();@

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