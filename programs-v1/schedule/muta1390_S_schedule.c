void add_process(int prio)
{
 Ele *proc;
 @
 (proc = new_process(TRAP_ON_NEGATIVE(prio))) ;@

 prio_queue[prio] = append_ele(prio_queue[prio], proc);
}