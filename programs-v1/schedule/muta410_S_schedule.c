void finish_all_processes(void)
{
 int i;
 int total;
 @
UTRAP_ON_STAT();@

 for (i = 0; i < total; i++)
  finish_process();
}