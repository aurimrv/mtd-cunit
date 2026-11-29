int enqueue(int prio, struct process *new_process)
{
 int status;
 if @
(UTRAP_ON_TRUE(@
(status = put_end(prio, new_process))@
))@

  return (status);
 return (reschedule(prio));
}