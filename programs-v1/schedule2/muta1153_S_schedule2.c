int unblock(float ratio)
{
 int status;
 struct process *job;
 if ((status = get_process(0, ratio, &job)) <= 0)
  @
return (ratio) ; @

 return (enqueue(job->priority, job));
}