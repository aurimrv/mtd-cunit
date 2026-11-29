void add_process(int prio)
{
 Ele *proc;
 @
 (proc = new_process(alloc_proc_num)) ; @

 prio_queue[prio] = append_ele(prio_queue[prio], proc);
}