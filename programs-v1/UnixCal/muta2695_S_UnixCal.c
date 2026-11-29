void pstr(char *str, int n)
{
 int i;
 char *s;
 s = str;
 i = n;
 while (i--)
  if (*s++ == '\0')
   s[-1] = ' ';
 i = n + 1;
 @
do@
 @
@

  if (*--s != ' ')
   break;
 @
while@
@
(i--);
@
s[1] = '\0';
 printf("%s\n", str);
}