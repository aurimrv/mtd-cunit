int enqueue(int prio, struct process *new_process)
{
 int status;
 if @
( (status = put_end(PRED(prio) , new_process)) )@

  return (status);
 return (reschedule(prio));
}