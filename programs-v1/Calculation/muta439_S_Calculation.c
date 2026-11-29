int abss(int a)
{
 if (a < 0)
  @
return (FnNegate(TRAP_ON_POSITIVE(a))) ;@

 else
  return a;
}