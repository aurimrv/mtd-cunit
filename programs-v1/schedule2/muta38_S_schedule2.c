int enqueue(int prio, struct process *new_process)
{
 int status;
 @
UTRAP_ON_STAT();@
return (reschedule(prio));
}