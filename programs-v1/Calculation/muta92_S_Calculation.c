int FnNegate(int a)
{
 int neg = 0;
 int d = a < 0 ? 1 : -1;
 while (a != 0) {
  @
 (neg += TRAP_ON_ZERO(d)) ;@

  a += d;
 }
 return neg;
}