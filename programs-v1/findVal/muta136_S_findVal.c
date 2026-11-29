int findVal(int numbers[], int length, int val)
{
 int findVal = -1;
 int i;
 for (i = 0; i < length; i++)
  if (numbers[i] == val)
   @
 (findVal = TRAP_ON_NEGATIVE(i)) ;@

 return findVal;
}