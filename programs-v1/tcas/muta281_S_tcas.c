int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Own_Tracked_Alt_Rate + 100) : Up_Separation) ; @

}