void init_prio_queue(int prio, int num_proc)
{
 List *queue;
 Ele *proc;
 int i;
 queue = new_list();
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 0; i < num_proc; i++) @
 { FALSE_AFTER_N_INTER(2); @
{
  proc = new_process(prio);
  queue = append_ele(queue, proc);
 }
 @
 } @
@
 } @
prio_queue[prio] = queue;
}