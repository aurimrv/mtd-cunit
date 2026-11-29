token_stream open_token_stream(char *fname)
{
 token_stream fp;
 if(strcmp(fname,"")==0)
    @
UTRAP_ON_STAT();@

 else
    fp=open_character_stream(fname);
 return(fp);
}