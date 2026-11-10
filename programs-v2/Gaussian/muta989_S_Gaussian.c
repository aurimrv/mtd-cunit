double Phi2(double z, double mu, double sigma)
{
 if (sigma == 0.0) {
  if (z < mu)
   return 0.0;
  if (z > mu)
   @
UTRAP_ON_STAT();@

  return 0.5;
 }
 return Phi201((z - mu) / sigma);
}