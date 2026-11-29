void add_process(int prio)
{
 Ele *proc;
 proc = new_process(prio);
 @
 (prio_queue[alloc_proc_num] = append_ele(prio_queue[prio] , proc)) ; @

}