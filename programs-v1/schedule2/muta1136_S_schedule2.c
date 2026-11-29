int unblock(float ratio)
{
 int status;
 struct process *job;
 if @
( ((status = get_process(0 , TRAP_ON_NEGATIVE(ratio) , (& job))) <= 0) )@

  return (status);
 return (enqueue(job->priority, job));
}