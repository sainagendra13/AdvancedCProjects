#include "view.h"
#include "edit.h"
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Invalid Arguments passed\n");
        printf("*************************USAGE**************************\n");
        printf("View: ./a.out -v <FILENAME>\n");
        printf("Edit: ./a.out -e <FILENAME> <MODIFIER> <TAG_CONTENT>\n");
        return 1;
    }
    if (check_operation(argv) == view)
    {
        printf("Selected View for %s\n", argv[2]);
        mp3reader mpreader;

        viewdetails(argv, &mpreader);
    }
    else if (check_operation(argv) == edit)
    {
        printf("Selected Edit for %s\n", argv[2]);
        mp3reader mpeditor;
        edit_details(argv, &mpeditor);
    }
    else
    {
        printf("Invalid Arguments passed\n");
        printf("*************************USAGE**************************\n");
        printf("View: ./a.out -v <FILENAME>\n");
        printf("Edit: ./a.out -e <FILENAME> <MODIFIER> <TAG_CONTENT>\n");
        return 1;
    }

    return 0;
}