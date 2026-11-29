int Inhibit_Biased_Climb(void)
{
 @
return (Alt_Layer_Value ? (Up_Separation + 100) : Up_Separation) ; @

}