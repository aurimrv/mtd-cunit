void enqueue(BoundedQueue *q, int e)
{
 if (q->size == q->capacity) {
  printf("Queue is Full\n");
 } else {
  @
 ((q->size) = (TRAP_ON_NEGATIVE((q->size)) + 1)) ;@

  q->elements[q->back] = e;
  q->back = (q->back + 1) % q->capacity;
 }
}