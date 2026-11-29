void dispatch(void)
{
 int command, prio, status;
 float ratio;
 struct process *process;
 while ((status = get_command(&command, &prio, &ratio)) > 0) {
  schedule(command, prio, ratio);
 }
 @
;@
exit_here(0);
}