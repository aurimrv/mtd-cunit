int is_str_constant(token str)
{
  int i=1;
  if ( *str =='"')
     { @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while (*(str+i)!='\0')
         @
 { FALSE_AFTER_N_INTER(2); @
{ if(*(str+i)=='"')
             return(1);
           else
           i++;
         }
     @
 } @
@
 } @
return(0);
    }
  else
    return(0);
}