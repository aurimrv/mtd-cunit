void printBoundedQueue(BoundedQueue *q)
{
 int i, e;
 printf("[");
 for (i = 0; i < q->size; i++) {
  e = q->elements[(q->front + i) % q->capacity];
  printf("%d", e);
  if @
( (i < (TRAP_ON_ZERO((q->size)) - 1)) )@
 {
   printf(", ");
  }
 }
 printf("]\n");
}