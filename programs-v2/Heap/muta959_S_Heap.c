int isSorted(char *a[], int length)
{
 int i;
 for (i = 1; i < length; i++)
  if (less02(a[i], a[i - 1]))
   @
UTRAP_ON_STAT();@

 return 1;
}