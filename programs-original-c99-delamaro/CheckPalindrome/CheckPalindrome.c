#include <stdio.h>
#include <string.h>

int isPalindrome(char s[])
{
	int low = 0;

	int high = strlen(s) - 1;

	while (low < high) {
		if (s[low] != s[high])
			return 0;

		low++;
		high--;
	}

	return 1;
}

/* ---- main() kept verbatim from the original Delamaro program (CheckPalindrome.c) ---- */
int main(int argc, char *argv[]) {

char *p = argv[1];

if (isPalindrome(p))
  printf("%s is a palindrome",p);
else
  printf("%s is not a palindrome",p);

}
