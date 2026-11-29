int enqueue(int prio, struct process *new_process)
{
 int status;
 if (status = put_end(prio, new_process))
  @
return (TRAP_ON_NEGATIVE(status)) ;@

 return (reschedule(prio));
}