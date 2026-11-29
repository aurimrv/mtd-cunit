int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Two_of_Three_Reports_Valid + 100) : Up_Separation) ; @

}