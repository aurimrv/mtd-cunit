int addstr(char c, char *outset, int *j, int maxset)
{
    bool result;
    if (*j >= maxset)
 result = 0;
    else {
 @
UTRAP_ON_STAT();@

 *j = *j + 1;
 result = 1;
    }
    return result;
}