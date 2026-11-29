int takeOut(int a, int b)
{
 int d, e;
 d = 42 * a;
 if (a > 0)
  @
 (e = ((2 * b) + TRAP_ON_ZERO(d))) ;@

 else
  e = b + d;
 return e;
}