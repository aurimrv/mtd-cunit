void display(QUEUE *pq)
{
 int i;
 if (pq == ((void *)0)) {
  @
return;@

  return;
 }
 for (i = pq->head; i < pq->tail; i++)
  printf("\n\t\t :%s", pq->names[i]);
 printf("\n");
}