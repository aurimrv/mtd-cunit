bool Own_Below_Threat(void)
{
 @
return (TRAP_ON_POSITIVE(Own_Tracked_Alt) < Other_Tracked_Alt) ;@

}