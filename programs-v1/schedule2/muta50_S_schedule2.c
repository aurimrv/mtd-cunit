int enqueue(int prio, struct process *new_process)
{
 int status;
 if @
( (status = put_end(prio , current_job)) ) @

  return (status);
 return (reschedule(prio));
}