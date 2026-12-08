int push(int value)
{
 stack_link new_node;
 size++;
 new_node = (stack_link) malloc(sizeof(stack_list));
 if @
(UTRAP_ON_TRUE(@
(!new_node)@
))@
 {
  printf("Error\n");
  return 0;
 }
 if (size == 1)
  bottom = new_node;
 new_node->above = ((void *)0);
 new_node->below = ((void *)0);
 new_node->data = value;
 join(new_node, top);
 top = new_node;
 return 1;
}