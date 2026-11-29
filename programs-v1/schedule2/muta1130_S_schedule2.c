int unblock(float ratio)
{
 int status;
 struct process *job;
 if @
(UTRAP_ON_FALSE(@
((status = get_process(0, ratio, &job)) <= 0)@
))@

  return (status);
 return (enqueue(job->priority, job));
}