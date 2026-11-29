int is_str_constant(token str)
{
  int i=1;
  if ( *str =='"')
     { @
do@
 @
@

         { if(*(str+i)=='"')
             return(1);
           else
           i++;
         }
     @
while@
@
(*(str+i)!='\0');
@
return(0);
    }
  else
    return(0);
}