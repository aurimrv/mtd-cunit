void print_stack(void)
{
 stack_link b = bottom;
 printf("Bottom - up: ");
 while @
( (b) )@
 {
  printf("%d ", b->data);
  b = b->above;
 }
 printf("\n");
}