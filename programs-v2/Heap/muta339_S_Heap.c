void sink(char *pq[], int k, int N)
{
 int j;
 while @
( ((2 * k) <= __MININT__) )@
 {
  j = 2 * k;
  if (j < N && less01(pq, j, j + 1))
   j++;
  if (!less01(pq, k, j))
   break;
  exch(pq, k, j);
  k = j;
 }
}