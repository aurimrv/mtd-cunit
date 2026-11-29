void add_process(int prio)
{
 Ele *proc;
 proc = new_process(prio);
 @
 (prio_queue[num_processes] = append_ele(prio_queue[prio] , proc)) ; @

}