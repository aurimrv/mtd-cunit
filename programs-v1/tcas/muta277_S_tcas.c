int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Own_Tracked_Alt + 100) : Up_Separation) ; @

}