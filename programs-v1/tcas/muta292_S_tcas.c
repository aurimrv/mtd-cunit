int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Up_Separation + 100) : Own_Tracked_Alt_Rate) ; @

}