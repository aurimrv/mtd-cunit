void schedule(void)
{
 int i;
 cur_proc = ((void *)0);
 for (i = 3; i > 0; i--) {
  if @
( (alloc_proc_num > 0) ) @
 {
   cur_proc = prio_queue[i]->first;
   prio_queue[i] = del_ele(prio_queue[i], cur_proc);
   return;
  }
 }
}