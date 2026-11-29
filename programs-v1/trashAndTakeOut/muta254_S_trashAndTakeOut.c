void trash(int x)
{
 int m, n, o;
 m = 0;
 if (x > 0)
  m = 4;
 if (x > 5)
  n = 3 * m;
 else
  @
 (n = (4 * TRAP_ON_NEGATIVE(m))) ;@

 o = takeOut(m, n);
 printf("o is: %d\n", o);
}