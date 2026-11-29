Ele * new_ele(int new_num)
{
 Ele *ele;
 ele = (Ele *) malloc(sizeof(Ele));
 @
return ele;@

 ele->prev = ((void *)0);
 ele->val = new_num;
 return ele;
}