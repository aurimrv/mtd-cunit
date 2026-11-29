int FnTimes(int a, int b)
{
 int sum = 0;
 int iter;
 if @
( (a < __MININT__) )@

  return FnTimes(b, a);
 for (iter = abss(b); iter > 0; --iter) {
  sum += a;
 }
 if (b < 0)
  sum = FnNegate(sum);
 return sum;
}