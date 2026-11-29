int numZero(int arr[], int size)
{
 int i, count = 0;
 for (i = 0; i < size; i++) {
  if @
( (arr[PRED(i)] == 0) )@
 {
   count++;
  }
 }
 return count;
}