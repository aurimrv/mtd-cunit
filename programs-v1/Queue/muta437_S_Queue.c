void display(QUEUE *pq)
{
 int i;
 @
UTRAP_ON_STAT();@
for (i = pq->head; i < pq->tail; i++)
  printf("\n\t\t :%s", pq->names[i]);
 printf("\n");
}