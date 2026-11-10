double Phi2(double z, double mu, double sigma)
{
 if (sigma == 0.0) {
  if (z < mu)
   return 0.0;
  if (z > mu)
   return 1.0;
  return 0.5;
 }
 @
return (Phi201(((TRAP_ON_NEGATIVE(z) - mu) / sigma))) ;@

}