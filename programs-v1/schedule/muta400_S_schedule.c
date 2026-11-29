void finish_all_processes(void)
{
 int i;
 int total;
 total = num_processes;
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 0; i < total; i++)
  @
 { FALSE_AFTER_N_INTER(2); @
finish_process();
@
 } @
@
 } @
}