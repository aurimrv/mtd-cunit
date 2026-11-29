int Inhibit_Biased_Climb(void)
{
 @
return (Own_Tracked_Alt_Rate ? (Up_Separation + 100) : Up_Separation) ; @

}