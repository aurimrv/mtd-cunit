void quantum_expire(void)
{
 int prio;
 schedule();
 @
UTRAP_ON_STAT();@
}