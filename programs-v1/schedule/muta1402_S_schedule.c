void add_process(int prio)
{
 Ele *proc;
 proc = new_process(prio);
 @
 (prio_queue[prio] = append_ele(prio_queue[alloc_proc_num] , proc)) ; @

}