int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Up_Separation + 100) : TRAP_ON_POSITIVE(Up_Separation)) ;@

}