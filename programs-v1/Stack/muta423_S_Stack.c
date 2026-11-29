void print_stack(void)
{
 stack_link b = bottom;
 printf("Bottom - up: ");
 @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while (b != ((void *)0)) @
 { TRAP_AFTER_N_INTER(2); @
{
  printf("%d ", b->data);
  b = b->above;
 }
 @
 } @
@
 } @
printf("\n");
}