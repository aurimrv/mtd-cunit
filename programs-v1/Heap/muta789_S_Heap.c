void sort(char *pq[], int length)
{
 int k;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (k = length / 2; k >= 1; k--)
  @
 { FALSE_AFTER_N_INTER(2); @
sink(pq, k, length);
 @
 } @
@
 } @
while (length > 1) {
  exch(pq, 1, length--);
  sink(pq, 1, length);
 }
}