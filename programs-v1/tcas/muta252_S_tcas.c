int Inhibit_Biased_Climb(void)
{
 @
return (TRAP_ON_NEGATIVE(Climb_Inhibit) ? (Up_Separation + 100) : Up_Separation) ;@

}