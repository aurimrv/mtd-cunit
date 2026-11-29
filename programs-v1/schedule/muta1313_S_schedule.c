void block_process(void)
{
 schedule();
 if @
(UTRAP_ON_FALSE(@
(cur_proc)@
))@
 {
  block_queue = append_ele(block_queue, cur_proc);
 }
}