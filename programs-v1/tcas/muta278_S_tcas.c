int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Other_Tracked_Alt + 100) : Up_Separation) ; @

}