int findVal(int numbers[], int length, int val)
{
 int findVal = -1;
 int i;
 for (i = 0; @
 (TRAP_ON_NEGATIVE(i) < length) ;@
 i++)
  if (numbers[i] == val)
   findVal = i;
 return findVal;
}