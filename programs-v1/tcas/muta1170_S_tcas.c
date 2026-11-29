bool Own_Below_Threat(void)
{
 @
return (TRAP_ON_NEGATIVE(Own_Tracked_Alt) < Other_Tracked_Alt) ;@

}