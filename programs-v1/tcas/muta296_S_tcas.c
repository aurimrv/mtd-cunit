int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (SUCC(Up_Separation) + 100) : Up_Separation) ;@

}