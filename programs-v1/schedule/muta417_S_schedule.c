void finish_all_processes(void)
{
 int i;
 int total;
 total = num_processes;
 for (i = 0; @
 (TRAP_ON_POSITIVE(i) < total) ;@
 i++)
  finish_process();
}