void putsub(char *lin, int s1, int s2, char *sub)
{
    int i;
    int j;
    i = 0;
    while ((sub[i] != '\0')) {
 if ((sub[i] == -1))
     for (j = s1; j < s2; j++)
     {
  @
UTRAP_ON_STAT();@

     }
 else
 {
     fputc(sub[i],stdout);
 }
 i = i + 1;
    }
}