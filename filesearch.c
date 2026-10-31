#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>    
#include <sys/stat.h>  
#include <sys/types.h>
#include <fcntl.h>     
#include <unistd.h>     
#include <time.h>
#include <errno.h>

#define PREFIX "movies_"
#define EXT    ".csv"

int is_candidate(const char *name) {
   size_t len = strlen(name);
   size_t prefix_len = strlen(PREFIX);
   size_t ext_len = strlen(EXT);


   if (len < prefix_len + ext_len) return 0;
   // Compare name and PREFIX for prefix_len characters. ensure file starts with movies_
   if (strncmp(name, PREFIX, prefix_len) != 0) return 0;
   // Check to see if extension is .csv
   if (strcmp(name + len - ext_len, EXT) != 0) return 0;
   return 1;
}

// Help print errors for the find_file function
void print_error(const char *label) {
    char buf[256];
    int n = snprintf(buf, sizeof(buf), "%s: %s\n", label, strerror(errno));
    write(STDERR_FILENO, buf, n);
}

// Find the largest or smallest file.
int find_file(int get_largest, char *result, size_t size) {
   DIR *dir = opendir(".");
   if (dir == NULL) {
       print_error("opendir");
       return -1;
   }
   struct dirent *entry;
   struct stat st;
   // keep track of total size in bytes
   off_t best_size = 0;
   int found = 0;

   while ((entry = readdir(dir)) != NULL) {
       if (!is_candidate(entry->d_name)) {
        continue;
       }
       if (stat(entry->d_name, &st) == -1) {
        continue;
       }
       if(!S_ISREG(st.st_mode)) {
        continue; 
       }


       int new_large = get_largest ? (st.st_size > best_size) : (st.st_size < best_size);

       // This keeps the current file if there is a tie
       if (!found || new_large) {
           best_size = st.st_size;
           strncpy(result, entry->d_name, size - 1);
           result[size - 1] = '\0';
           found = 1;
       }
   }
   closedir(dir);
   return found ? 0: -1;
}


// Check the user given file name
int file_exists(const char *name) {
   struct stat st;
   return stat(name, &st) == 0 && S_ISREG(st.st_mode);
}


int create_dir(char *name, size_t size) {
    struct stat st;

    while (1) {
        // generate dir with random int
        int r = random();
        snprintf(name, size, "%s.movies.%d", "leekalv", r);
    
        // if the name already exists, try again
        if (stat(name, &st) == 0) {
            continue;
        }
        // Permissions for owner are read, write, and execute. Group has read and execute permission. 
        if (mkdir(name, 0750) == -1) {
                printf("Could not create directory %s\n", name);
                return -1;
            }
    
    chmod(name,0750);
    return 0;
    }
}

// Parse csv and write year files to new dir.
void write_file(const char *dirname, int year, const char *title) {
    char path[256];
    // construct path
    snprintf(path, sizeof(path), "%s/%d.txt", dirname, year);

    // new directory: owner can read and write. group can only read
    int file_descriptor = open(path, O_RDWR | O_CREAT | O_APPEND, 0640);
    // file_descriptor returns -1 for errors
    if (file_descriptor == -1) {
        print_error("open");
        return;
    }
    fchmod(file_descriptor, 0640);                  

    write(file_descriptor, title, strlen(title));    
    write(file_descriptor, "\n", 1);
    close(file_descriptor);
}



void process_file(const char *filename) {
    char dirname[256];
    if (create_dir(dirname, sizeof(dirname)) == -1) {
        return;
    } 
    printf("Created directory with name %s\n", dirname);

    FILE *filepointer = fopen(filename, "r");
    if (filepointer == NULL) {
        print_error("fopen");
        return;
    }

    char *line = NULL;
    size_t cap = 0;

    // skip the header
    getline(&line, &cap, filepointer);           

    while (getline(&line, &cap, filepointer) != -1) {   
        char *saveptr;
        char *title = strtok_r(line, ",", &saveptr);
        char *year  = strtok_r(NULL, ",", &saveptr);
        if (title == NULL || year == NULL) continue;

        write_file(dirname, atoi(year), title);
    }

    free(line);                         
    fclose(filepointer);
}

// Loops until a file is chosen.
void pick_file(char *chosen, size_t size) {
    while (1) {
        printf("\nWhich file you want to process?\n");
        printf("Enter 1 to pick the largest file\n");
        printf("Enter 2 to pick the smallest file\n");
        printf("Enter 3 to specify the name of a file\n\n");
        printf("Enter a choice from 1 to 3: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            if (find_file(choice == 1, chosen, size) == 0) {
                return;
            }
            printf("No matching file was found. Try again\n");
        } else if (choice == 3) {
            printf("Enter the complete file name: ");
            scanf("%255s", chosen);         
            if (file_exists(chosen)) return;
            printf("The file %s was not found. Try again\n", chosen);
        } else {
            printf("You entered an incorrect choice. Try again.\n");
        }
    }
}

int main(void) {
    // need to seed random 
    srandom(time(NULL));
    while (1) {
        printf("\n1. Select file to process\n");
        printf("2. Exit the program\n\n");
        printf("Enter a choice 1 or 2: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            char chosen[256];
            pick_file(chosen, sizeof(chosen));
            printf("Now processing the chosen file named %s\n", chosen);
            process_file(chosen);
        } else if (choice == 2) {
            break;
        } else {
            printf("You entered an incorrect choice. Try again.\n");
        }
    }
    return 0;
}
