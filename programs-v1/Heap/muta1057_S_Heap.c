void show(char *a[], int length)
{
 int i;
 for (i = 0; @
 (TRAP_ON_POSITIVE(i) < length) ;@
 i++) {
  printf("%s\n", a[i]);
 }
}