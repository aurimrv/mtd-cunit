int isFull(BoundedQueue *q)
{
 @
return (TRAP_ON_NEGATIVE((q->size)) == (q->capacity)) ;@

}