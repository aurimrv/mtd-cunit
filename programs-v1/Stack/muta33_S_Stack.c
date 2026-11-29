void join(stack_link above, stack_link below)
{
 if (below != ((void *)0))
  below->above = above;
 if @
(UTRAP_ON_FALSE(@
(above != ((void *)0))@
))@

  above->below = below;
}