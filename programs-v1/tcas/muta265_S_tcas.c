int Inhibit_Biased_Climb(void)
{
 @
return (Own_Tracked_Alt ? (Up_Separation + 100) : Up_Separation) ; @

}