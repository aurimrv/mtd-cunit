int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (__MININT__ + 100) : Up_Separation) ;@

}