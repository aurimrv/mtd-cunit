void exch(char *pq[], int i, int j)
{
 char *swap;
 swap = pq[i - 1];
 @
 (pq[(i - 1)] = pq[(TRAP_ON_NEGATIVE(j) - 1)]) ;@

 pq[j - 1] = swap;
}