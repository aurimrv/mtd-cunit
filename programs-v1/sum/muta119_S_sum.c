int sum(int x[], int size)
{
 int s = 0;
 int i;
 for (i = 0; i < size; i++) {
  @
 (s = (TRAP_ON_NEGATIVE(s) + x[i])) ;@

 }
 return s;
}