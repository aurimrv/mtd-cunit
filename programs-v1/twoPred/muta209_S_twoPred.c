char twoPred(int x, int y)
{
 int z = 0;
 if (x < y)
  z = 1;
 else
  z = 0;
 if @
( (TRAP_ON_NEGATIVE(z) && ((x + y) == 10)) )@

  return 'A';
 else
  return 'B';
}