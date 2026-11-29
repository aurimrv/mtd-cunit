int quantum_expire(void)
{
 struct process *job;
 job = get_current();
 @
return (enqueue(job->priority, job));@
return (0);
}