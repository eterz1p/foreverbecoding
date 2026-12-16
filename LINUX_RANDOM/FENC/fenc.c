#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h> // getcwd.
#include <sys/stat.h>
#include <assert.h>
#include <dirent.h>

#define log_error(...) do { fprintf(stderr, __VA_ARGS__); } while (0)

//////////////////////////
// FILE HANDLING
//////////////////////////
typedef struct {
    FILE* f;
    size_t size;
    char* file_name;
} FileHandle;

FileHandle* file_open(const char* file_name, const char* modes)
{
    FileHandle* file = malloc(sizeof(*file));
    if (file == NULL) {
        return NULL;
    }

    file->f = fopen(file_name, modes);
    if (file->f == NULL) {
        free(file);
        return NULL;
    }

    fseek(file->f, 0L, SEEK_END);
    file->size = ftell(file->f);
    rewind(file->f);

    file->file_name = strdup(file_name); // Should be checked for NULL.

    return file;
}

FileHandle* file_create(const char* file_name)
{
    return file_open(file_name, "wx");
}

int file_get_fd(FileHandle* file)
{
    assert(file!=NULL);
    return fileno(file->f);
}

void file_close(FileHandle* file)
{
    if (file != NULL) {
        if (file->f) {
            fclose(file->f);
        }
        free(file->file_name);
        free(file);
    }
}

void file_print_stats(FileHandle* file)
{
    assert(file!=NULL && "Null file handle!");
    fprintf(stdout, "[FILE NAME: %s]\n", file->file_name); 
    fprintf(stdout, "[FILE SIZE: %zu]\n", file->size); 
    fprintf(stdout, "[RAW FD: %d]\n", file_get_fd(file)); 
}

void* file_load_contents(FileHandle* file)
{
    void* contents = malloc(file->size + 1);
    if (contents == NULL) {
        return NULL;
    }
    
    rewind(file->f);
    if (fread(contents, 1, file->size, file->f) == 0) {
        free(contents);
        return NULL;
    }
    ((char*)contents)[file->size] = '\0';

    return contents;
}
//////////////////////////
//////////////////////////

//struct dirent {
//   ino_t          d_ino;       /* Inode number */
//   off_t          d_off;       /* Not an offset; see below */
//   unsigned short d_reclen;    /* Length of this record */
//   unsigned char  d_type;      /* Type of file; not supported
//                                  by all filesystem types */
//   char           d_name[256]; /* Null-terminated filename */
//};

// DT_BLK      This is a block device.
// DT_CHR      This is a character device.
// DT_DIR      This is a directory.
// DT_FIFO     This is a named pipe (FIFO).
// DT_LNK      This is a symbolic link.
// DT_REG      This is a regular file.
// DT_SOCK     This is a UNIX domain socket.
// DT_UNKNOWN  The file type could not be determined.

// RETURN VALUE
// On success, readdir() returns a pointer to a dirent structure.  (This structure may be statically allocated; do
// not attempt to free(3) it.)
//
// If  the end of the directory stream is reached, NULL is returned and errno is not changed.  If an error occurs,
// NULL is returned and errno is set to indicate the error.  To distinguish end of stream from an error, set errno
// to zero before calling readdir() and then check the value of errno if NULL is returned.

// const char* file_type_from_stat(mode_t mode)
// {
//     if (S_ISREG(mode))  return "Regular File";
//     if (S_ISDIR(mode))  return "Directory";
//     if (S_ISLNK(mode))  return "Symbolic Link";
//     if (S_ISCHR(mode))  return "Character Device";
//     if (S_ISBLK(mode))  return "Block Device";
//     if (S_ISFIFO(mode)) return "FIFO (Named Pipe)";
//     if (S_ISSOCK(mode)) return "UNIX Domain Socket";
//     return "Unknown";
// }

const char* file_type_to_str(unsigned int file_type)
{
    switch (file_type)
    {
    case DT_BLK:     return "Block Device";
    case DT_CHR:     return "Character Device";
    case DT_DIR:     return "Directory";
    case DT_FIFO:    return "FIFO (Named Pipe)";
    case DT_LNK:     return "Symbolic Link";
    case DT_REG:     return "Regular File";
    case DT_SOCK:    return "UNIX Domain Socket";
    case DT_UNKNOWN: return "Unknown";
    default:         return "Unknown";
    }
}

int my_mkdir(size_t much)
{
    char buf[256];
    getcwd(buf, sizeof(buf));
    mkdir(buf, 0);
    return 0;
}


int main(void) 
{
    const char* dir_path = ".";
   
    DIR* dir = opendir(dir_path);
    if (dir == NULL) {
        log_error("Failed to open dir at %s! Errno: %s\n", dir_path, strerror(errno));
        return 1;
    }
    
    struct dirent* entry;
    errno = 0;

    while ((entry = readdir(dir)) != NULL) {
        
        if (strcmp(".", entry->d_name) == 0) continue;
        if (strcmp("..", entry->d_name) == 0) continue;

        printf("[%s -> %s]\n", entry->d_name, file_type_to_str(entry->d_type)); 
    }

    if (errno != 0) {
        perror("readdir");
    }

    closedir(dir);
    
    return 0; 
}
// struct dirent *ent;
// errno = 0;
//
// while ((ent = readdir(dir)) != NULL)
// {
//     if (ent->d_type == DT_UNKNOWN)
//     {
//         struct stat st;
//         fstatat(dirfd(dir), ent->d_name, &st, AT_SYMLINK_NOFOLLOW);
//         printf("%s: %s\n", ent->d_name, file_type_from_stat(st.st_mode));
//     }
//     else
//     {
//         printf("%s: %s\n", ent->d_name,
//                file_type_to_str(ent->d_type));
//     }
// }
//
// if (errno != 0)
//     perror("readdir");
