void finish_all_processes(void)
{
 int i;
 int total;
 @
 (total = alloc_proc_num) ; @

 for (i = 0; i < total; i++)
  finish_process();
}