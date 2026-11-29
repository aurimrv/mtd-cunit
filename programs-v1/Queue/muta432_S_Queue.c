void display(QUEUE *pq)
{
 int i;
 if @
(UTRAP_ON_TRUE(@
(pq == ((void *)0))@
))@
 {
  printf("Invalid Queue\n");
  return;
 }
 for (i = pq->head; i < pq->tail; i++)
  printf("\n\t\t :%s", pq->names[i]);
 printf("\n");
}