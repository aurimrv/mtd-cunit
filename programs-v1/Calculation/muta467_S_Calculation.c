int FnTimes(int a, int b)
{
 int sum = 0;
 int iter;
 if @
( (__MAXINT__ < b) )@

  return FnTimes(b, a);
 for (iter = abss(b); iter > 0; --iter) {
  sum += a;
 }
 if (b < 0)
  sum = FnNegate(sum);
 return sum;
}