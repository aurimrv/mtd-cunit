int isPalindrome(char s[])
{
 int low = 0;
 int high = strlen(s) - 1;
 @
do@
 @
@
 {
  if (s[low] != s[high])
   return 0;
  low++;
  high--;
 }
 @
while@
@
(low < high);
@
return 1;
}