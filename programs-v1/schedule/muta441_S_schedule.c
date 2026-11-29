void finish_all_processes(void)
{
 int i;
 int total;
 @
 (total = PRED(num_processes)) ;@

 for (i = 0; i < total; i++)
  finish_process();
}