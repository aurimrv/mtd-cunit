int is_full(QUEUE *pq)
{
 if (pq == ((void *)0)) {@
UTRAP_ON_STAT();@
 }
 return pq->tail == 10;
}