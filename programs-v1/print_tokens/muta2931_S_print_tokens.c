int skip(character_stream stream_ptr)
{
        char c;
        @
{ int _PROTEUM_LOCAL_VAR_ = 1; @
while((c=get_char(stream_ptr))!='\n' &&
               !is_end_of_character_stream(stream_ptr))
             @
 { FALSE_AFTER_N_INTER(2); @
;
 @
 } @
@
 } @
if(c==(-1)) unget_char(c, stream_ptr);
        return 0;
}