void exch(char *pq[], int i, int j)
{
 char *swap;
 @
 (swap = pq[(0 - 1)]) ;@

 pq[i - 1] = pq[j - 1];
 pq[j - 1] = swap;
}