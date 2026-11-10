void sort(char *a[], int sum)
{
 char *temp;
 int i, j;
 for (i = 0; i < sum - 1; i++)
  @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (j = i + 1; j < sum; j++)
   @
 { FALSE_AFTER_N_INTER(2); @
if (strcmp(a[i], a[j]) > 0) {
    temp = a[i];
    a[i] = a[j];
    a[j] = temp;
   }
@
 } @
@
 } @
}