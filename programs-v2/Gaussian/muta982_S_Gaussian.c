double Phi2(double z, double mu, double sigma)
{
 if @
(UTRAP_ON_FALSE(@
(sigma == 0.0)@
))@
 {
  if (z < mu)
   return 0.0;
  if (z > mu)
   return 1.0;
  return 0.5;
 }
 return Phi201((z - mu) / sigma);
}