bool get_line(char *s, int maxsize)
{
    char *result;
    @
 (result = fgets(s , 0 , stdin)) ;@

    return (result != ((void *)0));
}