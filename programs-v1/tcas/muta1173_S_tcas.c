bool Own_Below_Threat(void)
{
 @
return (Own_Tracked_Alt < TRAP_ON_NEGATIVE(Other_Tracked_Alt)) ;@

}