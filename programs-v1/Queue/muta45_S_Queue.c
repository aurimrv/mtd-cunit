void init(QUEUE *pq)
{
 if (pq == ((void *)0)) {@
UTRAP_ON_STAT();@
 }
 pq->head = pq->tail = 0;
}