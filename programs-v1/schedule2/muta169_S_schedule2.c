void dispatch(void)
{
 int command, prio, status;
 float ratio;
 struct process *process;
 @
UTRAP_ON_STAT();@
if (status < 0)
  exit_here(status);
 exit_here(0);
}