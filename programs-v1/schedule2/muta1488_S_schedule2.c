int reschedule(int prio)
{
 if (current_job && prio > current_job->priority) {
  @
 (put_end(TRAP_ON_ZERO((current_job->priority)) , current_job)) ;@

  current_job = (struct process *)0;
 }
 get_current();
 return (0);
}