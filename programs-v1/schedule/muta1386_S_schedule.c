void add_process(int prio)
{
 Ele *proc;
 @
UTRAP_ON_STAT();@

 prio_queue[prio] = append_ele(prio_queue[prio], proc);
}