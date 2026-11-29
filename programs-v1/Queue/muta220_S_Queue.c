int is_empty(QUEUE *pq)
{
 if (pq == ((void *)0)) {
  printf("Invalid Queue\n");
  @
UTRAP_ON_STAT();@

 }
 if (pq->head == pq->tail) {
  init(pq);
  return 1;
 } else
  return 0;
}