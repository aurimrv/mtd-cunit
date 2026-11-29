int isSorted(char *a[], int length)
{
 int i;
 for (i = 1; @
 (i < (-1)) ;@
 i++)
  if (less02(a[i], a[i - 1]))
   return 0;
 return 1;
}