void finish_all_processes(void)
{
 int i;
 int total;
 total = num_processes;
 for (i = 0; @
 (num_processes < total) ; @
 i++)
  finish_process();
}