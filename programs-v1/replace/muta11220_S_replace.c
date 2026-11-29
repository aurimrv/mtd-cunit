void change(char *pat, char *sub)
{
    string line;
    bool result;
    @
UTRAP_ON_STAT();@

    while ((result)) {
 subline(line, pat, sub);
 result = get_line(line, 100);
    }
}