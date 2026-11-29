void quantum_expire(void)
{
 int prio;
 schedule();
 if (cur_proc) {
  prio = cur_proc->priority;
  @
 (prio_queue[prio] = append_ele(prio_queue[SUCC(prio)] , cur_proc)) ;@

 }
}