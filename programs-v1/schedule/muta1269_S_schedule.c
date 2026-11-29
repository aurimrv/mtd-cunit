void quantum_expire(void)
{
 int prio;
 schedule();
 if @
(UTRAP_ON_FALSE(@
(cur_proc)@
))@
 {
  prio = cur_proc->priority;
  prio_queue[prio] = append_ele(prio_queue[prio], cur_proc);
 }
}