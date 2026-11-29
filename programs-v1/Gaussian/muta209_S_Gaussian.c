double phi(double x, double mu, double sigma)
{
 if (sigma == 0.0)
  return (__builtin_nanf (""));
 @
return (phi01(((x - mu) / TRAP_ON_ZERO(sigma))) / sigma) ;@

}