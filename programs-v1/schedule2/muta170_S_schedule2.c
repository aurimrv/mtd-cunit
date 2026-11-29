void dispatch(void)
{
 int command, prio, status;
 float ratio;
 struct process *process;
 while ((status = get_command(&command, &prio, &ratio)) > 0) {
  schedule(command, prio, ratio);
 }
 if (status < 0)
  @
UTRAP_ON_STAT();@

 exit_here(0);
}