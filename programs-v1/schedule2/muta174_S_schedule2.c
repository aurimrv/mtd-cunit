void dispatch(void)
{
 int command, prio, status;
 float ratio;
 struct process *process;
 @
do@
 @
@
 {
  schedule(command, prio, ratio);
 }
 @
while@
@
((status = get_command(&command, &prio, &ratio)) > 0);
@
if (status < 0)
  exit_here(status);
 exit_here(0);
}