#include <stdlib.h> /* exit, atoi, malloc, free */
#include <stdio.h>
#include <unistd.h>     /* read, write, close */
#include <string.h>     /* memcpy, memset */
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>
#include "helper.h"
#include "requests.h"
#include <string>

char *compute_get_request(char *host, char *url,
                          char *session_cookie, char *JWT)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "GET %s HTTP/1.1", url);

    compute_message(message, line);

    sprintf(line, "Host: %s:%d", host, SERVER_PORT);
    compute_message(message, line);

    // add session cookie if it exists
    if (session_cookie)
    {
        sprintf(line, "Cookie: session=%s", session_cookie);
        compute_message(message, line);
    }

    // add JWT if it exists
    if (JWT)
    {
        sprintf(line, "Authorization: Bearer %s", JWT);
        compute_message(message, line);
    }
    compute_message(message, "");
    return message;
}

char *compute_post_request(char *host, char *url, char *content_type, nlohmann::json message_content, char *session_cookie, char *JWT)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s:%d", host, SERVER_PORT);
    compute_message(message, line);

    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);

    sprintf(line, "Content-Length: %d", message_content.dump().length());
    compute_message(message, line);

    // add session cookie if it exists
    if (session_cookie)
    {
        sprintf(line, "Cookie: session=%s", session_cookie);
        compute_message(message, line);
    }

    // add JWT if it exists
    if (JWT)
    {
        sprintf(line, "Authorization: Bearer %s", JWT);
        compute_message(message, line);
    }

    sprintf(body_data_buffer, "\r\n%s", message_content.dump().c_str());

    memset(line, 0, LINELEN);
    compute_message(message, body_data_buffer);

    free(line);
    free(body_data_buffer);

    return message;
}

char *compute_delete_request(char *host, char *url, char *session_cookie, char *JWT)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s", host);
    compute_message(message, line);

    // add session cookie if it exists
    if (session_cookie)
    {
        sprintf(line, "Cookie: session=%s", session_cookie);
        compute_message(message, line);
    }

    // add JWT if it exists
    if (JWT)
    {
        sprintf(line, "Authorization: Bearer %s", JWT);
        compute_message(message, line);
    }

    compute_message(message, "");

    free(line);

    return message;
}

char *compute_put_request(char *host, char *url, char *content_type, nlohmann::json message_content,
                          char *session_cookie, char *JWT)
{
    char *message = (char *)calloc(BUFLEN, sizeof(char));
    char *line = (char *)calloc(LINELEN, sizeof(char));
    char *body_data_buffer = (char *)calloc(LINELEN, sizeof(char));

    sprintf(line, "PUT %s HTTP/1.1", url);
    compute_message(message, line);

    sprintf(line, "Host: %s:%d", host, SERVER_PORT);
    compute_message(message, line);

    sprintf(line, "Content-Type: %s", content_type);
    compute_message(message, line);

    sprintf(line, "Content-Length: %d", message_content.dump().length());
    compute_message(message, line);

    // add session cookie if it exists
    if (session_cookie)
    {
        sprintf(line, "Cookie: session=%s", session_cookie);
        compute_message(message, line);
    }

    // add JWT if it exists
    if (JWT)
    {
        sprintf(line, "Authorization: Bearer %s", JWT);
        compute_message(message, line);
    }

    sprintf(body_data_buffer, "\r\n%s", message_content.dump().c_str());

    memset(line, 0, LINELEN);
    compute_message(message, body_data_buffer);

    free(line);
    free(body_data_buffer);

    return message;
}