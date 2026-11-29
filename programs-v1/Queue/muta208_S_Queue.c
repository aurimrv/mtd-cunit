int is_empty(QUEUE *pq)
{
 @
;@
if (pq->head == pq->tail) {
  init(pq);
  return 1;
 } else
  return 0;
}