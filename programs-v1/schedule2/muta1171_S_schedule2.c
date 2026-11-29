int quantum_expire(void)
{
 struct process *job;
 @
return (0);@

 if (job) {
  current_job = (struct process *)0;
  return (enqueue(job->priority, job));
 }
 return (0);
}