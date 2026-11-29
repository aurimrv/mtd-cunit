bool Own_Above_Threat(void)
{
 @
return (TRAP_ON_NEGATIVE(Other_Tracked_Alt) < Own_Tracked_Alt) ;@

}