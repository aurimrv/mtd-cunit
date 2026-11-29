double phi(double x, double mu, double sigma)
{
 if @
( (PRED(sigma) == 0.0) )@

  return (__builtin_nanf (""));
 return phi01((x - mu) / sigma) / sigma;
}