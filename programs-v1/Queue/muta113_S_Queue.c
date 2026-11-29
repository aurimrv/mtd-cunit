int is_full(QUEUE *pq)
{
 if @
(UTRAP_ON_TRUE(@
(pq == ((void *)0))@
))@
 {
  printf("Invalid Queue\n");
  return -1;
 }
 return pq->tail == 10;
}