int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Down_Separation + 100) : Up_Separation) ; @

}