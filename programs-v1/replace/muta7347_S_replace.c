bool getsub(char *arg, char *sub)
{
    int makeres;
    @
 (makeres = makesub(arg , 0 , '\0' , arg)) ; @

    return (makeres > 0);
}