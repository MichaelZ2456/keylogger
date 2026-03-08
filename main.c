#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *logfile;
    char ch;

    printf("Keyboard logger started. Press ESC to exit.\n");

    logfile = fopen("keylog.txt", "a");
    if (logfile == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    fprintf(logfile, "\n=== Session started ===\n");
    fflush(logfile);

    while(1) {
        ch = getchar();
        if(ch == 27) {
            break;
        }

        fprintf(logfile, "%c", ch);
        fflush(logfile);

        printf("Key pressed: %c\n", ch);
    }

    fprintf(logfile, "\n=== Session ended ===\n");
    fclose(logfile);
    printf("Logger stopped. Check keylog.txt\n");

    return 0;
}