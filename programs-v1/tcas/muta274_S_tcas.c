int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (High_Confidence + 100) : Up_Separation) ; @

}