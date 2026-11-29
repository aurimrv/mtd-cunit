void change(char *pat, char *sub)
{
    string line;
    bool result;
    result = get_line(line, 100);
    @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while ((result)) @
 { FALSE_AFTER_N_INTER(2); @
{
 subline(line, pat, sub);
 result = get_line(line, 100);
    }
@
 } @
@
 } @
}