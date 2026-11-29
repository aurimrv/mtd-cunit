void dispatch(void)
{
 int command;
 int prio;
 float ratio;
 int status;
 for (status = fscanf(mystdin, "%d", &command);
      ((status != (-1)) && status);
      status = fscanf(mystdin, "%d", &command)) {
  @
UTRAP_ON_STAT();@

 }
}