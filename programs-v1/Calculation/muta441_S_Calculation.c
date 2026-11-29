int abss(int a)
{
 if (a < 0)
  @
return (FnNegate(TRAP_ON_ZERO(a))) ;@

 else
  return a;
}