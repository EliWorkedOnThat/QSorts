// QSort - A tool for sorting files via extension

// Included Header Files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Function prototype
int isValidDirectory(const char *path);
int createQSortHome(const char *homeName);
void scanDirectory(const char *basePath);
void processFile(const char *filePath);


    //Define Structs for mapping file extensions
    typedef struct {
        const char *extension;
        const char *folder;
    } ExtensionMap;

    //Array of known file extensions and their corresponding folders
    ExtensionMap extensionTable[] = {

    // Images
    {".jpg", "Images"},
    {".jpeg", "Images"},
    {".png", "Images"},
    {".gif", "Images"},
    {".bmp", "Images"},
    {".webp", "Images"},
    {".svg", "Images"},

    // Documents
    {".pdf", "Documents"},
    {".txt", "Documents"},
    {".doc", "Documents"},
    {".docx", "Documents"},
    {".xls", "Documents"},
    {".xlsx", "Documents"},
    {".ppt", "Documents"},
    {".pptx", "Documents"},
    {".odt", "Documents"},

    // Code
    {".c", "Code"},
    {".cpp", "Code"},
    {".h", "Code"},
    {".py", "Code"},
    {".js", "Code"},
    {".html", "Code"},
    {".css", "Code"},
    {".java", "Code"},
    {".cs", "Code"},
    {".json", "Code"},

    // Archives
    {".zip", "Archives"},
    {".rar", "Archives"},
    {".7z", "Archives"},
    {".tar", "Archives"},
    {".gz", "Archives"},

    // Audio
    {".mp3", "Audio"},
    {".wav", "Audio"},
    {".flac", "Audio"},
    {".aac", "Audio"},

    // Video
    {".mp4", "Video"},
    {".mkv", "Video"},
    {".avi", "Video"},
    {".mov", "Video"},
    {".wmv", "Video"}

};

// Calculate the number of entries in the extension table
const size_t extensionCount = sizeof(extensionTable) / sizeof(extensionTable[0]);


//Home Folder Name Constant
const char *homeFolder = "QSortHome";

//Main Function
int main() {

    // Initial buffer capacity
    size_t capacity = 1024;

    // Allocate initial buffer
    char *pPath = malloc(capacity * sizeof(char));
    if (pPath == NULL) {
        printf("Initial memory allocation failed.\n");
        return 1;
    }

    size_t length = 0; // Tracks total length of input read so far

    // Loop until the user provides a valid directory path
    do {
        printf("Enter Directory Path: ");

        length = 0; // Reset length for each new input attempt

        // Keep reading until full line is captured
        while (1) {

            // Read input into remaining buffer space
            if (fgets(pPath + length, capacity - length, stdin) == NULL) {
                printf("Input error.\n");
                free(pPath);
                return 1;
            }

            // Update total length after reading
            length += strlen(pPath + length);

            // If newline found, input is complete
            if (length > 0 && pPath[length - 1] == '\n') {
                pPath[length - 1] = '\0';  // Remove newline character
                break;                      // Exit inner reading loop
            }

            // If we reach here, buffer was filled without newline
            // Double the buffer size
            capacity *= 2;

            char *temp = realloc(pPath, capacity);
            if (temp == NULL) {
                printf("Memory reallocation failed.\n");
                free(pPath);
                return 1;
            }

            pPath = temp;
        }

        // Confirm input for debugging / feedback
        printf("You entered: %s\n", pPath);

        // If invalid, loop again with a message
        if (!isValidDirectory(pPath)) {
            printf("Invalid or non-existent directory. Please try again.\n\n");
        }

    } while (!isValidDirectory(pPath)); // Repeat until a valid directory is provided

    // SUCCESS: Valid directory path received
    printf("SUCCESS: Valid directory path confirmed.\n");

    // Attempt to create QSortHome directory
    if(!createQSortHome(homeFolder)){
        printf("Failed to create QSortHome directory. Exiting.\n");
        return 1;
    }

    // Confirm creation of QSortHome
    printf("QSort home folder ready at: %s\n", homeFolder);

    //Scan the provided directory path and process files
    scanDirectory(pPath);

    // Free allocated memory before continuing
    free(pPath);

    // Next steps: scanning the directory, creating QSort folders, sorting files, etc.

    return 0;
}

// Function to check if PATH exists and is a directory
int isValidDirectory(const char *path) {

    // Get file attributes of the path
    DWORD attributes = GetFileAttributesA(path);

    // Check if path exists
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return 0; // Path does not exist
    }

    // Check if path is a directory
    if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
        return 1; // Valid directory
    }

    return 0; // Exists but is not a directory
}

//Function to create QSort Housing Directory
int createQSortHome(const char *homeName){
    DWORD attributes = GetFileAttributesA(homeName);

    //Check if the directory already exists
    if (attributes != INVALID_FILE_ATTRIBUTES){
        if (attributes & FILE_ATTRIBUTE_DIRECTORY){
            
            return 1;
        } else {
            printf("A file with the name '%s' already exists and is not a directory.\n", homeName);
            return 0;
        }
    }

        // Folder does not exist, attempt to create it
    if (CreateDirectoryA(homeName, NULL) == 0) {
        // Failed to create folder
        printf("Error: Failed to create directory '%s'.\n", homeName);
        return 0;
    }

    // Success
    return 1;
}

//Function to iterate and scan through the provided directory path
void scanDirectory (const char *basePath){

    // Buffer to hold the search path
    char searchPath[MAX_PATH];

    // Construct the search path by appending "\*" to the base path
    snprintf(searchPath , MAX_PATH , "%s\\*", basePath);

    //Setup for windows api
    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFileA(searchPath, &findData);

    //Catch error if the directory cannot be opened
    if(hFind == INVALID_HANDLE_VALUE){
        printf("Error: Unable to open directory '%s'.\n", basePath);
        return;
    }

    //Do Loop
    do {

        //Skip the current and parent directory entries
        if(strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0){
            continue;
        }

        //Build the full path of the current entry
        char fullPath[MAX_PATH];
        snprintf(fullPath, MAX_PATH, "%s\\%s", basePath, findData.cFileName);

        //Check if the entry is a directory and print it
        if(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY){
            printf("[DIR] , %s\n", fullPath);

            //Recursively scan the subdirectory
            scanDirectory(fullPath);

        }else{
            printf("[FILE] , %s\n", fullPath);
            processFile(fullPath);
        }

    } while (FindNextFileA(hFind, &findData));

    // Close the handle to the search results
    FindClose(hFind);
}

// Function to process scanned files on the fly for sorting
void processFile(const char *filePath) {

    // Find the last dot in the filename to get the extension
    const char *dot = strrchr(filePath, '.');

    const char *targetFolder = "Other"; // Default folder for unknown extensions

    // If no dot found or dot is the first char, treat as unknown extension
    if (!dot || dot == filePath) {
        printf("File '%s' has no extension. Placing in 'Other' folder.\n", filePath);
    } else {
        // Look for a matching extension in the table (case-insensitive)
        for (size_t i = 0; i < extensionCount; i++) {
            if (_stricmp(dot, extensionTable[i].extension) == 0) {
                targetFolder = extensionTable[i].folder;
                break;
            }
        }
    }

    // Build full path to the folder inside QSortHome
    char folderPath[MAX_PATH];
    snprintf(folderPath, MAX_PATH, "%s\\%s", homeFolder, targetFolder);

    // Ensure folder exists, create if it doesn't
    DWORD attributes = GetFileAttributesA(folderPath);
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        if (CreateDirectoryA(folderPath, NULL) == 0) {
            printf("Failed to create folder: %s\n", folderPath);
            return;
        }
    }

    // Extract the filename from the full path
    const char *fileName = strrchr(filePath, '\\');
    if (fileName) {
        fileName++; // Skip the backslash
    } else {
        fileName = filePath; // No backslash found, use entire path
    }

    // Build the final destination path
    char finalPath[MAX_PATH];
    snprintf(finalPath, MAX_PATH, "%s\\%s", folderPath, fileName);

    // Move the file into the target folder
    if (MoveFileA(filePath, finalPath) == 0) {
        printf("Failed to move file: %s\n", filePath);
    } else {
        printf("Moved: %s → %s\n", filePath, finalPath);
    }
}
