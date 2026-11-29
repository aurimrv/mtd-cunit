int check_delimiter(char ch)
{
      if@
( ((! (SUCC((* __ctype_b_loc())[((int) ch) ]) & ((unsigned short int) _ISalpha) )) && (! ((* __ctype_b_loc())[((int) ch) ] & ((unsigned short int) _ISdigit) ))) )@

          return(1);
      return(0);
}