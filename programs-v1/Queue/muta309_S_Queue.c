char *dequeue(QUEUE *pq)
{
 if (pq == ((void *)0)) {
  printf("Invalid Queue\n");
  @
return pq->names[(pq->head)++];@

 } else if (is_empty(pq)) {
  printf("Queue is empty\n");
  return ((void *)0);
 }
 return pq->names[(pq->head)++];
}