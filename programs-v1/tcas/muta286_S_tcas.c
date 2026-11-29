int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Up_Separation + 100) : Down_Separation) ; @

}