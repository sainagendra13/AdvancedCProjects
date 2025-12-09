#ifndef MP3EDITOR
#define MP3EDITOR
#include<stdio.h>

typedef enum
{
    success, failure
}Status;

typedef enum
{
    view,
    edit,
    unsupported

}Operation;

typedef struct 
{
    FILE *fptr_name;
    int size_properties;
    char edit_tag[5];
    char *edit_value;

}mp3reader;


#endif