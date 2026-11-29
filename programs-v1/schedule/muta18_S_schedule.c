Ele * new_ele(int new_num)
{
 Ele *ele;
 ele = (Ele *) malloc(sizeof(Ele));
 ele->next = ((void *)0);
 @
return ele;@

 ele->val = new_num;
 return ele;
}