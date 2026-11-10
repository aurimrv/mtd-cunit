void exch(char *pq[], int i, int j)
{
 char *swap;
 swap = pq[i - 1];
 @
 (pq[(SUCC(i) - 1)] = pq[(j - 1)]) ;@

 pq[j - 1] = swap;
}