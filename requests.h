#ifndef _REQUESTS_
#define _REQUESTS_

#include "nlohmann/json.hpp"
#include "nlohmann/json_fwd.hpp"

#define SERVER_IP "63.32.125.183"
#define SERVER_PORT 8081
#define CONTENT_TYPE_JSON "application/json"

#define ADMIN_AUTH_PATH "/api/v1/tema/admin/login"
#define USER_AUTH_PATH "/api/v1/tema/user/login"
#define GET_LIBRARY_ACCESS_PATH "/api/v1/tema/library/access"

#define USERS_ROOT_PATH "/api/v1/tema/admin/users"
#define MOVIES_ROOT_PATH "/api/v1/tema/library/movies"
#define COLLECTIONS_ROOT_PATH "/api/v1/tema/library/collections"

#define LOGOUT_ADMIN_PATH "/api/v1/tema/admin/logout"
#define LOGOUT_USER_PATH "/api/v1/tema/user/logout"

char *compute_get_request(char *host, char *url,
                          char *session_cookie, char *JWT);

char *compute_post_request(char *host, char *url, char *content_type,
                           nlohmann::json message_content, char *session_cookie, char *JWT);

char *compute_delete_request(char *host, char *url, char *session_cookie, char *JWT);

char *compute_put_request(char *host, char *url, char *content_type,
                          nlohmann::json message_content, char *session_cookie, char *JWT);

#endif