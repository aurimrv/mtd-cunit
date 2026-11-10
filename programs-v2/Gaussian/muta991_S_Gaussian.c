double Phi2(double z, double mu, double sigma)
{
 if (sigma == 0.0) {
  if (z < mu)
   return 0.0;
  if (z > mu)
   return 1.0;
  @
UTRAP_ON_STAT();@

 }
 return Phi201((z - mu) / sigma);
}