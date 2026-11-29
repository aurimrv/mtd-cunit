int is_empty(QUEUE *pq)
{
 if (pq == ((void *)0)) {
  @
UTRAP_ON_STAT();@

  return -1;
 }
 if (pq->head == pq->tail) {
  init(pq);
  return 1;
 } else
  return 0;
}