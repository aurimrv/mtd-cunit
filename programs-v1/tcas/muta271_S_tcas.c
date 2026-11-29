int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Cur_Vertical_Sep + 100) : Up_Separation) ; @

}