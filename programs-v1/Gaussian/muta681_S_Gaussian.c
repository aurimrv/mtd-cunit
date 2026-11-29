double Phi201(double z)
{
 double sum = 0.0, term = z;
 int i;
 if (__builtin_isnan (z))
  return (__builtin_nanf (""));
 if (z < -8.0)
  return 0.0;
 if (z > 8.0)
  return 1.0;
 for (i = 3; sum + term != sum; i += 2) {
  sum = sum + term;
  @
 (term = (((term * z) * z) / TRAP_ON_NEGATIVE(i))) ;@

 }
 return 0.5 + sum * phi01(z);
}