void quantum_expire(void)
{
 int prio;
 schedule();
 if (cur_proc) {
  @
UTRAP_ON_STAT();@

  prio_queue[prio] = append_ele(prio_queue[prio], cur_proc);
 }
}