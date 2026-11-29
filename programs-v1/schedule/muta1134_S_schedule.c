void unblock_process(float ratio)
{
 int count;
 int n;
 Ele *proc;
 int prio;
 if (block_queue) {
  count = block_queue->mem_count;
  n = (int)(count * ratio + 1);
  proc = find_nth(block_queue, n);
  if (proc) {
   @
UTRAP_ON_STAT();@

   prio = proc->priority;
   prio_queue[prio] = append_ele(prio_queue[prio], proc);
  }
 }
}