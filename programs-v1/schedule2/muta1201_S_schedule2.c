int quantum_expire(void)
{
 struct process *job;
 job = get_current();
 if @
( (current_job) ) @
 {
  current_job = (struct process *)0;
  return (enqueue(job->priority, job));
 }
 return (0);
}