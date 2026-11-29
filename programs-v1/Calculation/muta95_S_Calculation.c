int FnNegate(int a)
{
 int neg = 0;
 int d = a < 0 ? 1 : -1;
 while (a != 0) {
  neg += d;
  @
 (a += TRAP_ON_ZERO(d)) ;@

 }
 return neg;
}