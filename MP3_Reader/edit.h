#ifndef EDIT_H
#define EDIT_H
#include "mp3_editor.h"
/* Edit function prototypes*/

/* Validate Command line args*/
Status validate_edit(char *argv[], mp3reader *mpreader);

/* Edit details function*/
Status edit_details(char *argv[], mp3reader *mpreader);

/* resizing the properties*/
int new_property_size(mp3reader *mpreader);

/* Update size to stream*/
Status update_size_to_stream(int size, FILE *fptr);

/*Update tag data to stream */
Status update_tag_data(mp3reader *mpreader,FILE *fptr, long tad_end);

#endif