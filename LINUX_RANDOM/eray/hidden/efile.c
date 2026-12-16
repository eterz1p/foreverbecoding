//////////////////////////
// FILE HANDLING
//////////////////////////
typedef struct {
    FILE* f;
    size_t size;
    const char* file_name;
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

    file->file_name = file_name;

    return file;
}

void file_close(FileHandle* file)
{
    if (file != NULL) {
        if (file->f) {
            fclose(file->f);
        }
        free(file);
    }
}

void* file_load_contents(FileHandle* file)
{
    void* contents = malloc(file->size + 1);
    if (contents == NULL) {
        return NULL;
    }

    if (fread(contents, 1, file->size, file->f) == 0) {
        free(contents);
        return NULL;
    }
    ((char*)contents)[file->size] = '\0';

    return contents;
}
//////////////////////////
//////////////////////////
