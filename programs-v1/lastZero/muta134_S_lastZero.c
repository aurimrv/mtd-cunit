int lastZero(int x[], int length)
{
 int i;
 int index = -1;
 for (i = 0; i < length; i++) {
  if (x[i] == 0) {
   @
 (index = TRAP_ON_NEGATIVE(i)) ;@

  }
 }
 return index;
}