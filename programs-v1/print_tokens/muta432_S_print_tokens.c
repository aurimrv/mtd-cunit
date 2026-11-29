int unget_char(CHARACTER ch, character_stream stream_ptr)
{
      if@
( (TRAP_ON_NEGATIVE((stream_ptr->stream_ind)) == 0) )@

          return 0;
      else
          stream_ptr->stream[--(stream_ptr->stream_ind)]=ch;
      return 0;
}