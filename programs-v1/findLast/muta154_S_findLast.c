int findLast(int x[], int y, int size)
{
 int i;
 for (i = size - 1; i >= 0; i--) {
  if @
( (x[TRAP_ON_NEGATIVE(i)] == y) )@
 {
   return i;
  }
 }
 return -1;
}