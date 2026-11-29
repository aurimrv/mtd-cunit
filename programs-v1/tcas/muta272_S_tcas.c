int Inhibit_Biased_Climb(void)
{
 @
return (Climb_Inhibit ? (Alt_Layer_Value + 100) : Up_Separation) ; @

}