int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (__MAXINT__ + 100) : Up_Separation) ;@

}