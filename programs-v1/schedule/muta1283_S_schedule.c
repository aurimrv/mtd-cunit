void quantum_expire(void)
{
 int prio;
 schedule();
 if (cur_proc) {
  prio = cur_proc->priority;
  @
 (prio_queue[prio] = append_ele(prio_queue[TRAP_ON_NEGATIVE(prio)] , cur_proc)) ;@

 }
}