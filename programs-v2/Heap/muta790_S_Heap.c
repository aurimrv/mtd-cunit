void sort(char *pq[], int length)
{
 int k;
 for (k = length / 2; k >= 1; k--)
  sink(pq, k, length);
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while (length > 1) @
 { FALSE_AFTER_N_INTER(2); @
{
  exch(pq, 1, length--);
  sink(pq, 1, length);
 }
@
 } @
@
 } @
}