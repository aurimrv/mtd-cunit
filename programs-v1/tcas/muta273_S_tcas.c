int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Climb_Inhibit + 100) : Up_Separation) ; @

}