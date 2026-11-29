char *dequeue(QUEUE *pq)
{
 if (pq == ((void *)0)) {
  @
UTRAP_ON_STAT();@

  return ((void *)0);
 } else if (is_empty(pq)) {
  printf("Queue is empty\n");
  return ((void *)0);
 }
 return pq->names[(pq->head)++];
}