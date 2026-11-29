void init(QUEUE *pq)
{
 if (pq == ((void *)0)) {
  printf("Invalid Queue\n");
  @
UTRAP_ON_STAT();@

 }
 pq->head = pq->tail = 0;
}