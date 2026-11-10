int less01(char *pq[], int i, int j)
{
 if @
(UTRAP_ON_FALSE(@
(strcmp(pq[i - 1], pq[j - 1]) < 0)@
))@

  return 1;
 else
  return 0;
}