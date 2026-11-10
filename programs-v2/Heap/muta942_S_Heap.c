int isSorted(char *a[], int length)
{
 int i;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 1; i < length; i++)
  @
 { FALSE_AFTER_N_INTER(2); @
if (less02(a[i], a[i - 1]))
   return 0;
 @
 } @
@
 } @
return 1;
}