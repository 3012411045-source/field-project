#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to decode URL-encoded characters (like %20 -> space)
void urldecode(char *src, char *dest) {
    char a, b;
    while (*src) {
        if ((*src == '%') &&
            ((a = src[1]) && (b = src[2])) &&
            (isxdigit(a) && isxdigit(b))) {
            if (a >= 'a') a -= 'a' - 'A';
            if (a >= 'A') a -= ('A' - 10);
            else a -= '0';
            if (b >= 'a') b -= 'a' - 'A';
            if (b >= 'A') b -= ('A' - 10);
            else b -= '0';
            *dest++ = 16 * a + b;
            src += 3;
        } else if (*src == '+') {
            *dest++ = ' ';
            src++;
        } else {
            *dest++ = *src++;
        }
    }
    *dest = '\0';
}

int main(void) {
    char *lenstr;
    char *postdata;
    int len;

    // Required CGI header
    printf("Content-type: text/html\n\n");

    // Get POST data length
    lenstr = getenv("CONTENT_LENGTH");
    if (lenstr == NULL) {
        printf("<h2>Error: No data received!</h2>");
        return 1;
    }
    len = atoi(lenstr);

    // Allocate buffer for input data
    postdata = (char *)malloc(len + 1);
    if (postdata == NULL) {
        printf("<h2>Error: Memory allocation failed!</h2>");
        return 1;
    }

    // Read POST data
    fread(postdata, 1, len, stdin);
    postdata[len] = '\0';

    // Decode POST data
    char decoded[2048];
    urldecode(postdata, decoded);

    // Output response
    printf("<html><head><title>Appointment Confirmation</title></head><body>");
    printf("<h1>Appointment Booked Successfully!</h1>");
    printf("<p><strong>Submitted Data:</strong></p>");
    printf("<p>%s</p>", decoded);
    printf("<br><a href='index.html'>Back to Home</a>");
    printf("</body></html>");

    free(postdata);
    return 0;
}
