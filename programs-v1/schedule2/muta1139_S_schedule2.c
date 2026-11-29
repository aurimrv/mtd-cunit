int unblock(float ratio)
{
 int status;
 struct process *job;
 if ((status = get_process(0, ratio, &job)) <= 0)
  @
return (TRAP_ON_NEGATIVE(status)) ;@

 return (enqueue(job->priority, job));
}