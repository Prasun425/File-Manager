/*gcc organizer.c -o organizer.exe*/
/*./organizer.exe*/

#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <direct.h>

/* Function to organize files by extension */
void organise(char folder[]) {

    DIR *dir = opendir(folder);

    if (dir == NULL) {
        printf("Cannot open folder.\n");
        return;
    }

    struct dirent *entry;

    printf("\nOrganizing files...\n\n");

    while ((entry = readdir(dir)) != NULL) {

        /* Get file extension */
        char *dot = strrchr(entry->d_name, '.');

        /* Skip files without extension */
        if (dot == NULL || dot == entry->d_name)
            continue;

        char *ext = dot + 1;

        /* Create folder for extension */
        char new_folder[300];
        sprintf(new_folder, "%s/%s", folder, ext);
        _mkdir(new_folder);

        /* Build full paths */
        char old_path[300];
        char new_path[300];

        sprintf(old_path, "%s/%s", folder, entry->d_name);
        sprintf(new_path, "%s/%s/%s", folder, ext, entry->d_name);

        /* Move file */
        if (rename(old_path, new_path) == 0) {
            printf("Moved: %-20s -> %s folder\n", entry->d_name, ext);
        }
    }

    closedir(dir);

    printf("\nOrganization complete.\n");
}

int main() {

    char folder[256];

    printf("Enter folder path: ");
    fgets(folder, sizeof(folder), stdin);

    /* Remove newline from input */
    folder[strcspn(folder, "\n")] = '\0';

    organise(folder);

    return 0;
}