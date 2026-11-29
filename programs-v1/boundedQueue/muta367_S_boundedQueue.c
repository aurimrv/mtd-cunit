void enqueue(BoundedQueue *q, int e)
{
 if (q->size == q->capacity) {
  printf("Queue is Full\n");
 } else {
  q->size = q->size + 1;
  q->elements[q->back] = e;
  @
 ((q->back) = (((q->back) + 1) % TRAP_ON_NEGATIVE((q->capacity)))) ;@

 }
}