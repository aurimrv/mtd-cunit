int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (TRAP_ON_POSITIVE(Up_Separation) + 100) : Up_Separation) ;@

}