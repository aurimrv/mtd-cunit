char *substr(char *str, int star, int len)
{
 char *st;
 int l;
 l = len - star;
 st = malloc(sizeof(char) * (l + 1));
 @
 (strncpy(st , (& str[TRAP_ON_NEGATIVE(star)]) , l)) ;@

 st[l] = '\0';
 return st;
}