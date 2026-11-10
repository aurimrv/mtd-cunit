void sink(char *pq[], int k, int N)
{
 int j;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while (2 * k <= N) @
 { FALSE_AFTER_N_INTER(2); @
{
  j = 2 * k;
  if (j < N && less01(pq, j, j + 1))
   j++;
  if (!less01(pq, k, j))
   break;
  exch(pq, k, j);
  k = j;
 }
@
 } @
@
 } @
}