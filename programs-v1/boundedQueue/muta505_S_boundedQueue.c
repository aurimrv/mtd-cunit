int isEmpty(BoundedQueue *q)
{
 @
return (TRAP_ON_NEGATIVE((q->size)) == 0) ;@

}