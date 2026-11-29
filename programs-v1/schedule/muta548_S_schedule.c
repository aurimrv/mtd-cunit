void schedule(void)
{
 int i;
 cur_proc = ((void *)0);
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (i = 3; i > 0; i--) @
 { FALSE_AFTER_N_INTER(2); @
{
  if (prio_queue[i]->mem_count > 0) {
   cur_proc = prio_queue[i]->first;
   prio_queue[i] = del_ele(prio_queue[i], cur_proc);
   return;
  }
 }
@
 } @
@
 } @
}