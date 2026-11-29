void init(QUEUE *pq)
{
 if @
(UTRAP_ON_TRUE(@
(pq == ((void *)0))@
))@
 {
  printf("Invalid Queue\n");
  return;
 }
 pq->head = pq->tail = 0;
}