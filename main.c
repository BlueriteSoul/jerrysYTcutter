#define WEBVIEW_IMPLEMENTATION

// Using the explicit full path as chosen for your project structure.
#include "libs/webview/core/include/webview/webview.h"
#include <stddef.h>
#include <stdio.h> // For file operations
#include <stdlib.h> // For malloc and free

#ifdef _WIN32
#include <windows.h>
#endif

// Utility function to read a file's entire contents into a dynamically allocated string.
// Caller is responsible for calling free() on the returned string.
char *read_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return NULL;
    }

    // Determine file size
    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    // Allocate memory for the file content (+1 for null terminator)
    char *string = (char*)malloc(fsize + 1);
    if (string == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for file %s\n", filename);
        fclose(f);
        return NULL;
    }

    // Read the file content
    size_t bytes_read = fread(string, 1, fsize, f);
    if (bytes_read != (size_t)fsize) {
        fprintf(stderr, "Error: Failed to read file contents for %s\n", filename);
        free(string);
        fclose(f);
        return NULL;
    }

    // Null-terminate the string
    string[fsize] = 0;
    fclose(f);
    return string;
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR lpCmdLine,
                   int nCmdShow) {
    (void)hInst;
    (void)hPrevInst;
    (void)lpCmdLine;
    (void)nCmdShow;
#else
int main(void) {
#endif
    // --- 1. Load HTML Content from File ---
    const char *html_filepath = "front_end/index.html";
    char *html_content = read_file(html_filepath);

    if (html_content == NULL) {
        // If file load fails, exit gracefully
        fprintf(stderr, "Application terminated due to missing HTML file.\n");
        return 1;
    }

    // Create a webview instance (0 means default window)
    webview_t w = webview_create(0, NULL);

    // Set window title
    webview_set_title(w, "File-Loaded Webview App");

    // Set window size (width, height, hint mode)
    // Making it a bit bigger since it's now a real app
    webview_set_size(w, 1440, 900, WEBVIEW_HINT_NONE);

    // --- 2. Load Content into Webview ---
    webview_set_html(w, html_content);

    // Free the dynamically allocated string once it's passed to webview
    free(html_content);

    // Start the event loop (blocking call)
    webview_run(w);

    // Clean up resources
    webview_destroy(w);
    return 0;
}
