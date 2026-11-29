int numZero(int arr[], int size)
{
 int i, count = 0;
 for (i = 0; @
 (TRAP_ON_NEGATIVE(i) < size) ;@
 i++) {
  if (arr[i] == 0) {
   count++;
  }
 }
 return count;
}