int skip(character_stream stream_ptr)
{
        char c;
        @
do@
@
@

             ;
 @
while@
@
((c=get_char(stream_ptr))!='\n' &&
               !is_end_of_character_stream(stream_ptr));
@
if(c==(-1)) unget_char(c, stream_ptr);
        return 0;
}