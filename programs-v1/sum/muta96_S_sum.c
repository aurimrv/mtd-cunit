int sum(int x[], int size)
{
 int s = 0;
 int i;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 0; i < size; i++) @
 { FALSE_AFTER_N_INTER(2); @
{
  s = s + x[i];
 }
 @
 } @
@
 } @
return s;
}