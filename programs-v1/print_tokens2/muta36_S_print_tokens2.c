character_stream open_character_stream(char *fname)
{ character_stream fp;
  if(fname == ((void *)0))
     fp=stdin;
  else if @
(UTRAP_ON_TRUE(@
((fp=fopen(fname,"r"))== ((void *)0))@
))@

  {
       fprintf(stdout, "The file %s doesn't exists\n",fname);
       exit(0);
  }
  return(fp);
}