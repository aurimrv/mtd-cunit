int put_end(int prio, struct process *process)
{
 struct process **next;
 if (prio > 3 || prio < 0)
  return (-4);
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
for (next = &prio_queue[prio].head; *next; next = &(*next)->next) @
 { FALSE_AFTER_N_INTER(2); @
;
 @
 } @
@
 } @
*next = process;
 prio_queue[prio].length++;
 return (0);
}