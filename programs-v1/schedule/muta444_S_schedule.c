void finish_all_processes(void)
{
 int i;
 int total;
 total = num_processes;
 for (i = 0; @
 (SUCC(i) < total) ;@
 i++)
  finish_process();
}