int is_empty(QUEUE *pq)
{
 if @
(UTRAP_ON_TRUE(@
(pq == ((void *)0))@
))@
 {
  printf("Invalid Queue\n");
  return -1;
 }
 if (pq->head == pq->tail) {
  init(pq);
  return 1;
 } else
  return 0;
}