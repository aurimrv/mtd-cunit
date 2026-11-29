int lastZero(int x[], int length)
{
 int i;
 int index = -1;
 for (i = 0; i < length; i++) {
  if @
( (x[TRAP_ON_NEGATIVE(i)] == 0) )@
 {
   index = i;
  }
 }
 return index;
}