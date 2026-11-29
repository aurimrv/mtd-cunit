double QChiSq(double chisq, int df)
{
 @
return (QGamma((((long) df)  / 2.0) , (chisq / 2.0))) ;@

}