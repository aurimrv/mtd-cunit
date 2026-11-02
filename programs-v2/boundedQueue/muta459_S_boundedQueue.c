int isFull(BoundedQueue *q)
{
 @
return ((q->size) == TRAP_ON_NEGATIVE((q->capacity))) ;@

}