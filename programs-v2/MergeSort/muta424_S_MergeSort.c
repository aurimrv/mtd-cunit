void mergeSort(int *list, int len)
{
 int firstHalf[len / 2];
 int secondHalfLength = len - len / 2;
 int secondHalf[secondHalfLength];
 if (len > 1) {
  arraycopy(list, 0, firstHalf, 0, len / 2);
  mergeSort(firstHalf, len / 2);
  arraycopy(list, len / 2, secondHalf, 0, secondHalfLength);
  mergeSort(secondHalf, secondHalfLength);
  @
 (merge(firstHalf , (len / 2) , secondHalf , TRAP_ON_NEGATIVE(secondHalfLength) , list)) ;@

 }
}