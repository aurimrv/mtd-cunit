void sink(char *pq[], int k, int N)
{
 int j;
 while (2 * k <= N) {
  @
UTRAP_ON_STAT();@

  if (j < N && less01(pq, j, j + 1))
   j++;
  if (!less01(pq, k, j))
   break;
  exch(pq, k, j);
  k = j;
 }
}