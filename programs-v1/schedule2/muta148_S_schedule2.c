void dispatch(void)
{
 int command, prio, status;
 float ratio;
 struct process *process;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while ((status = get_command(&command, &prio, &ratio)) > 0) @
 { FALSE_AFTER_N_INTER(2); @
{
  schedule(command, prio, ratio);
 }
 @
 } @
@
 } @
if (status < 0)
  exit_here(status);
 exit_here(0);
}