#ifndef VIEW_H
#define VIEW_H
#include "mp3_editor.h"
/* View Operation prototypes*/

/*Check operationtype*/
Operation check_operation(char *argv[]);

/* View Song details*/
void viewdetails(char *argv[], mp3reader *mpreader);

int get_size(FILE *fptr);

/* MP3 tag reader, analyser and printer*/
Status read_tag_and_data(mp3reader *mpreader);

/* Update to stream*/
Status update_stream(char *buffer,int size, FILE *fptr);
#endif