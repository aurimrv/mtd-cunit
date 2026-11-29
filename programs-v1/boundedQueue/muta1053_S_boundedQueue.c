void printBoundedQueue(BoundedQueue *q)
{
 int i, e;
 printf("[");
 for (i = 0; i < q->size; i++) {
  @
 (e = (q->elements)[(((q->front) + i) % TRAP_ON_NEGATIVE((q->capacity)))]) ;@

  printf("%d", e);
  if (i < q->size - 1) {
   printf(", ");
  }
 }
 printf("]\n");
}