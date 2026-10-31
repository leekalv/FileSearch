#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>    
#include <sys/stat.h>  
#include <sys/types.h>
#include <fcntl.h>     
#include <unistd.h>     

#define PREFIX "movies_"
#define EXT    ".csv"

int is_candidate(const char *name) {
   size_t len = strlen(name);
   size_t prefix_len = strlen(PREFIX);
   size_t ext_len = strlen(PREFIX);


   if (len < prefix_len + ext_len) return 0;
   // Compare name and PREFIX for prefix_len characters. ensure file starts with movies_
   if (strcmp(name, PREFIX, prefix_len) != 0) return 0;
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
       if (!is_candidate(entry->d_name)) continue;
       if (stat(entry->d_name, &st) == -1) continue;
       if(!S_ISREG(st.st_mode)) continue; 


       int new_large = get_largest_largest ? (st.st_size > best_size) : (st.st_size < best_size);
       if (!found || new_large) {
           best_size = st.st_size;
           strncpy(result, entry->d_name, size - 1);
           result[size - 1] = '\0';
           found = 1
       }
   }
}


// Check the user given file name
int file_exists(const char *name) {
   struct stat st;
   return stat(name, &st) == 0 && S_ISREG(st.st_mode)
}

int create_dir(char *name, size_t size) {
    while (1) {
        // generate dir with random int
        int r = random()
        snprintf(name, size, "%s.movies.%ld", "leekalv", r)
    }
    // if the name already exists, try again
    if (stat(name, %st) == 0) {
        continue;
    }
    // Permissions for owner are read, write, and execute. Group has read and write permission. 
    if (mkdir(name, 0750) == -1) {
            printf("Could not create directory %s\n", name);
            return -1;
        }
    
    chmod(name,0750);
    return 0;
}

void write_file(const char *dirname, int year, const char *title) {
    char path[256];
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