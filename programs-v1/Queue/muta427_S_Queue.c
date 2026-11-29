void display(QUEUE *pq)
{
 int i;
 @
;@
for (i = pq->head; i < pq->tail; i++)
  printf("\n\t\t :%s", pq->names[i]);
 printf("\n");
}