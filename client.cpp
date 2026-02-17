#include <iostream>
#include <string>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <vector>
#include "nlohmann/json.hpp"
#include "nlohmann/json_fwd.hpp"

#include "helper.h"
#include "requests.h"

using namespace std;

void get_session_cookie(string response, string &admin_session_cookie)
{
    string cookie = "Set-Cookie: session=";
    size_t pos = response.find(cookie);
    if (pos != string::npos)
    {
        pos += cookie.length();
        size_t end_pos = response.find(";", pos);
        if (end_pos != string::npos)
        {
            string session_id = response.substr(pos, end_pos - pos);
            admin_session_cookie = session_id;
        }
    }
}

void handler_admin_login(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Admin authenticated!" << endl;
    else if (response_first_line.find("403 FORBIDDEN") != string::npos)
    {
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_user_login(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    nlohmann::json json_response = nlohmann::json::parse(response_body);

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: User authenticated!" << endl;
    else
    {
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_logout_admin(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Admin logged out!" << endl;
    else
        cout << "ERROR: Admin not authenticated!" << endl;
}

void handler_logout_user(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: User logged out!" << endl;
    else
        cout << "ERROR: User not authenticated!" << endl;
}

void handler_add_new_user(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("201 CREATED") != string::npos)
        cout << "SUCCESS: User added successfully!" << endl;
    else if (response_first_line.find("") != string::npos)
        cout << "ERROR: User not added!" << endl;
}

void handler_get_users(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Users list received!" << endl;
    else if (response_first_line.find("403 FORBIDDEN") != string::npos)
        cout << "ERROR: You don't have a valid admin role!" << endl;

    nlohmann::json json_response = nlohmann::json::parse(response_body);
    for (int user_index = 0; user_index < json_response["users"].size(); user_index++)
    {
        cout << "#" << json_response["users"][user_index]["id"] << " " << json_response["users"][user_index]["username"].get<string>()
             << ":" << json_response["users"][user_index]["password"].get<string>() << endl;
    }
}

void handler_delete_user(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: User deleted successfully!" << endl;
    else if (response_first_line.find("403 FORBIDDEN") != string::npos)
        cout << "ERROR: You don't have a valid admin role!" << endl;
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
        cout << "ERROR: User not found!" << endl;
}

void handler_get_access(string response, string &jwt)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Library access granted!" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        jwt = json_response["token"].get<string>();
    }
    else
        cout << "ERROR: Access not granted!" << endl;
}

void handler_add_movie(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("201 CREATED") != string::npos)
        cout << "SUCCESS: Movie added successfully!" << endl;
    else
    {

        string response_body = response.substr(response.find("\r\n\r\n") + 4);
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_update_movie(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Movie updated successfully!" << endl;
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
        cout << "ERROR: JWT Token required!" << endl;
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
        cout << "ERROR: Movie not found!" << endl;
    else
    {
        nlohmann::json json_response = nlohmann::json::parse(response.substr(response.find("\r\n\r\n") + 4));
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_get_movie_list(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Movies list received!" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        for (int movie_index = 0; movie_index < json_response["movies"].size(); movie_index++)
        {
            cout << "#" << json_response["movies"][movie_index]["id"] << " " << json_response["movies"][movie_index]["title"].get<string>() << endl;
        }
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
    {
        cout << "ERROR: JWT Token required" << endl;
    }
}

void handler_get_movie(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Movie details received" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        cout << "Title: " << json_response["title"].get<string>() << endl;
        cout << "Year: " << json_response["year"].get<int>() << endl;
        cout << "Description: " << json_response["description"].get<string>() << endl;
        cout << "Rating: " << json_response["rating"].get<string>() << endl;
    }
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
    {
        cout << "ERROR: Movie with the provided ID not found!" << endl;
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
    {
        cout << "ERROR: JWT Token required" << endl;
    }
}

void handler_delete_movie(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Movie deleted successfully!" << endl;
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
        cout << "ERROR: JWT Token required!" << endl;
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
        cout << "ERROR: Movie not found!" << endl;
}

void handler_collection_list(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Collections list received!" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        for (int collection_index = 0; collection_index < json_response["collections"].size(); collection_index++)
        {
            cout << "#" << json_response["collections"][collection_index]["id"] << ": "
                 << json_response["collections"][collection_index]["title"].get<string>() << endl;
        }
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
    {
        cout << "ERROR: JWT Token required" << endl;
    }
}

void handler_add_movie_to_collection(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("201 CREATED") != string::npos)
        cout << "SUCCESS: Movie added to collection successfully!" << endl;
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
        cout << "ERROR: JWT Token required!" << endl;
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
        cout << "ERROR: Collection or movie not found!" << endl;
    else
    {
        nlohmann::json json_response = nlohmann::json::parse(response.substr(response.find("\r\n\r\n") + 4));
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_add_collection(string response, vector<string> &movie_ids, string &session_cookie, string &user_jwt, int connection)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("201 CREATED") != string::npos)
    {
        cout << "SUCCESS: Collection added successfully!" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response.substr(response.find("\r\n\r\n") + 4));
        int collection_id = json_response["id"].get<int>();

        for (const auto &movie_id : movie_ids)
        {
            nlohmann::json payload = nlohmann::json::object();
            payload["id"] = stoi(movie_id);

            string complete_add_movie_path = COLLECTIONS_ROOT_PATH + string("/") + to_string(collection_id) + "/movies";

            char *request = compute_post_request(SERVER_IP, (char *)complete_add_movie_path.c_str(),
                                                 CONTENT_TYPE_JSON, payload, (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
        }
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
        cout << "ERROR: JWT Token required!" << endl;
}

void handler_get_collection(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Collection details received" << endl;
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        cout << "title: " << json_response["title"].get<string>() << endl;
        cout << "owner: " << json_response["owner"].get<string>() << endl;
        for (const auto &movie : json_response["movies"])
        {
            cout << "#" << movie["id"].get<int>() << ": " << movie["title"].get<string>() << endl;
        }
    }
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
    {
        cout << "ERROR: Collection with the provided ID not found!" << endl;
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
    {
        cout << "ERROR: JWT Token required" << endl;
    }
}

void handler_delete_collection(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));

    if (response_first_line.find("200 OK") != string::npos)
        cout << "SUCCESS: Collection deleted successfully!" << endl;
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
        cout << "ERROR: JWT Token required!" << endl;
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
        cout << "ERROR: Collection not found!" << endl;
    else
    {
        nlohmann::json json_response = nlohmann::json::parse(response.substr(response.find("\r\n\r\n") + 4));
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

void handler_delete_movie_from_collection(string response)
{
    string response_first_line = response.substr(0, response.find("\r\n"));
    string response_body = response.substr(response.find("\r\n\r\n") + 4);

    if (response_first_line.find("200 OK") != string::npos)
    {
        cout << "SUCCESS: Movie deleted from collection successfully!" << endl;
    }
    else if (response_first_line.find("401 UNAUTHORIZED") != string::npos)
    {
        cout << "ERROR: JWT Token required! You don't have access to the library." << endl;
    }
    else if (response_first_line.find("403 FORBIDDEN") != string::npos)
    {
        cout << "ERROR: You are not the owner of this collection!" << endl;
    }
    else if (response_first_line.find("404 NOT FOUND") != string::npos)
    {
        cout << "ERROR: Collection or movie not found!" << endl;
    }
    else
    {

        // Parse the JSON response for additional error details
        nlohmann::json json_response = nlohmann::json::parse(response_body);
        string error_msg = json_response["error"].get<string>();
        cout << "ERROR: " << error_msg << endl;
    }
}

bool validate_username(string username)
{
    if (username.find(" ") != string::npos || username.size() == 0)
    {
        cout << "ERROR: Invalid username!" << endl;
        return false;
    }
    return true;
}

bool validate_password(string password)
{
    if (password.find(" ") != string::npos || password.size() == 0)
    {
        cout << "ERROR: Invalid password!" << endl;
        return false;
    }
    return true;
}

bool validate_id(string id)
{
    try
    {
        stoi(id);
    }
    catch (...)
    {
        cout << "ERROR: ID must be a valid number!" << endl;
        return false;
    }
    return true;
}

int main()
{
    string command;
    string session_cookie = "";
    string user_jwt = "";

    while (1)
    {
        int connection = open_connection(SERVER_IP, SERVER_PORT, AF_INET, SOCK_STREAM, 0);
        getline(cin, command);

        if (command == "login_admin")
        {
            nlohmann::json payload = nlohmann::json::object();
            string username, password;
            cout << "username=";
            getline(cin, username);
            cout << "password=";
            getline(cin, password);

            bool valid_username = validate_username(username);
            bool valid_password = validate_password(password);

            if (!valid_username || !valid_password)
            {
                close_connection(connection);
                continue;
            }
            payload["username"] = username;
            payload["password"] = password;

            char *request = compute_post_request(SERVER_IP, ADMIN_AUTH_PATH, CONTENT_TYPE_JSON,
                                                 payload, (char *)session_cookie.c_str(), NULL);

            send_to_server(connection, request);
            char *response = receive_from_server(connection);

            handler_admin_login(response);
            get_session_cookie(response, session_cookie);
        }
        else if (command == "add_user")
        {
            nlohmann::json payload = nlohmann::json::object();
            string username, password;
            cout << "username=";
            getline(cin, username);
            cout << "password=";
            getline(cin, password);

            bool valid_username = validate_username(username);
            bool valid_password = validate_password(password);
            if (!valid_username || !valid_password)
            {
                close_connection(connection);
                continue;
            }

            payload["username"] = username;
            payload["password"] = password;
            char *request = compute_post_request(SERVER_IP, USERS_ROOT_PATH, CONTENT_TYPE_JSON,
                                                 payload, (char *)session_cookie.c_str(), NULL);

            send_to_server(connection, request);
            char *response = receive_from_server(connection);

            handler_add_new_user(response);
        }
        else if (command == "get_users")
        {
            char *request = compute_get_request(SERVER_IP, USERS_ROOT_PATH,
                                                (char *)session_cookie.c_str(), NULL);
            send_to_server(connection, request);
            char *response = receive_from_server(connection);

            handler_get_users(response);
        }
        else if (command == "delete_user")
        {
            string username;
            cout << "username=";
            getline(cin, username);

            bool valid_username = validate_username(username);
            if (!valid_username)
            {
                close_connection(connection);
                continue;
            }

            string complete_delete_user_path = USERS_ROOT_PATH + string("/") + username;

            char *request = compute_delete_request(SERVER_IP, (char *)complete_delete_user_path.c_str(),
                                                   (char *)session_cookie.c_str(), NULL);
            send_to_server(connection, request);
            char *response = receive_from_server(connection);

            handler_delete_user(response);
        }
        else if (command == "logout_admin")
        {
            char *request = compute_get_request(SERVER_IP, LOGOUT_ADMIN_PATH, (char *)session_cookie.c_str(), NULL);
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_logout_admin(response);
            session_cookie.clear();
            user_jwt.clear();
        }
        else if (command == "login")
        {
            string username, pasword, admin_username;
            cout << "admin_username=";
            getline(cin, admin_username);
            cout << "username=";
            getline(cin, username);
            cout << "password=";
            getline(cin, pasword);

            bool valid_admin_username = validate_username(admin_username);
            bool valid_username = validate_username(username);
            bool valid_password = validate_password(pasword);
            if (!valid_admin_username || !valid_username || !valid_password)
            {
                close_connection(connection);
                continue;
            }

            nlohmann::json payload = nlohmann::json::object();
            payload["admin_username"] = admin_username;
            payload["username"] = username;
            payload["password"] = pasword;

            char *request = compute_post_request(SERVER_IP, USER_AUTH_PATH, CONTENT_TYPE_JSON,
                                                 payload, (char *)session_cookie.c_str(), NULL);

            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_user_login(response);
            get_session_cookie(response, session_cookie);
        }
        else if (command == "get_access")
        {
            char *request = compute_get_request(SERVER_IP, GET_LIBRARY_ACCESS_PATH,
                                                (char *)session_cookie.c_str(), NULL);
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_get_access(response, user_jwt);
        }
        else if (command == "get_movies")
        {
            char *request = compute_get_request(SERVER_IP, MOVIES_ROOT_PATH,
                                                (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_get_movie_list(response);
        }
        else if (command == "get_movie")
        {
            string movie_id;
            cout << "id=";
            getline(cin, movie_id);

            if (!validate_id(movie_id))
            {
                close_connection(connection);
                continue;
            }

            string complete_get_movie_path = MOVIES_ROOT_PATH + string("/") + movie_id;
            char *request = compute_get_request(SERVER_IP, (char *)complete_get_movie_path.c_str(),
                                                (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_get_movie(response);
        }
        else if (command == "add_movie")
        {
            string title, year, description, rating;
            cout << "title=";
            getline(cin, title);
            cout << "year=";
            getline(cin, year);
            cout << "description=";
            getline(cin, description);
            cout << "rating=";
            getline(cin, rating);

            nlohmann::json payload = nlohmann::json::object();
            payload["title"] = title;
            payload["description"] = description;

            try
            {
                payload["year"] = stoi(year);
            }
            catch (...)
            {
                cout << "ERROR: Year must be a valid number!" << endl;
                close_connection(connection);
                continue;
            }

            try
            {
                payload["rating"] = stof(rating);
            }
            catch (...)
            {
                cout << "ERROR: Rating must be a valid number!" << endl;
                close_connection(connection);
                continue;
            }

            char *request = compute_post_request(SERVER_IP, MOVIES_ROOT_PATH, CONTENT_TYPE_JSON,
                                                 payload, (char *)session_cookie.c_str(), (char *)user_jwt.c_str());

            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_add_movie(response);
        }
        else if (command == "delete_movie")
        {
            string movie_id;
            cout << "id=";
            getline(cin, movie_id);

            if (!validate_id(movie_id))
            {
                close_connection(connection);
                continue;
            }

            string complete_delete_movie_path = MOVIES_ROOT_PATH + string("/") + movie_id;
            char *request = compute_delete_request(SERVER_IP, (char *)complete_delete_movie_path.c_str(),
                                                   (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_delete_movie(response);
        }
        else if (command == "update_movie")
        {
            string id, title, year, description, rating;
            cout << "id=";
            getline(cin, id);
            cout << "title=";
            getline(cin, title);
            cout << "year=";
            getline(cin, year);
            cout << "description=";
            getline(cin, description);
            cout << "rating=";
            getline(cin, rating);

            if (!validate_id(id))
            {
                close_connection(connection);
                continue;
            }

            nlohmann::json payload = nlohmann::json::object();
            payload["title"] = title;
            payload["description"] = description;

            try
            {

                payload["year"] = stoi(year);
            }
            catch (...)
            {
                cout << "ERROR: Year must be a valid number!" << endl;
                close_connection(connection);
                continue;
            }

            try
            {

                payload["rating"] = stof(rating);
            }
            catch (...)
            {
                cout << "ERROR: Rating must be a valid number!" << endl;
                close_connection(connection);
                continue;
            }

            string complete_update_movie_path = MOVIES_ROOT_PATH + string("/") + id;

            char *request = compute_put_request(SERVER_IP, (char *)complete_update_movie_path.c_str(),
                                                CONTENT_TYPE_JSON, payload,
                                                (char *)session_cookie.c_str(), (char *)user_jwt.c_str());

            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_update_movie(response);
        }
        else if (command == "get_collections")
        {
            char *request = compute_get_request(SERVER_IP, COLLECTIONS_ROOT_PATH,
                                                (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_collection_list(response);
        }
        else if (command == "get_collection")
        {
            string collection_id;
            cout << "id=";
            getline(cin, collection_id);

            if (!validate_id(collection_id))
            {
                close_connection(connection);
                continue;
            }

            string complete_get_collection_path = COLLECTIONS_ROOT_PATH + string("/") + collection_id;
            char *request = compute_get_request(SERVER_IP, (char *)complete_get_collection_path.c_str(),
                                                (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_get_collection(response);
        }
        else if (command == "add_collection")
        {
            string title, movie_id;
            int num_movies;
            cout << "title=";
            getline(cin, title);
            cout << "num_movies=";
            string num_movies_str;
            getline(cin, num_movies_str);
            try
            {
                num_movies = stoi(num_movies_str);
                if (num_movies < 0)
                {
                    cout << "ERROR: Number of movies can't be negative!" << endl;
                    close_connection(connection);
                    continue;
                }
            }
            catch (...)
            {
                cout << "ERROR: Invalid number for num_movies!" << endl;
                close_connection(connection);
                continue;
            }

            vector<string> movie_ids;
            for (int i = 0; i < num_movies; i++)
            {
                cout << "movie_id[" << i << "]=";
                getline(cin, movie_id);

                movie_ids.push_back(movie_id);
            }
            nlohmann::json payload = nlohmann::json::object();
            payload["title"] = title;

            bool valid_movies = true;
            for (const auto &movie_id : movie_ids)
            {
                string complete_get_movie_path = MOVIES_ROOT_PATH + string("/") + movie_id;
                char *request = compute_get_request(SERVER_IP, (char *)complete_get_movie_path.c_str(),
                                                    (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
                send_to_server(connection, request);
                char *response = receive_from_server(connection);
                string response_str = string(response);

                string response_first_line = response_str.substr(0, response_str.find("\r\n"));
                if (response_first_line.find("200 OK") == string::npos)
                {
                    cout << "ERROR: Movie with ID " << movie_id << " not found!" << endl;
                    valid_movies = false;
                    break;
                }
            }

            if (!valid_movies)
            {
                close_connection(connection);
                continue;
            }

            char *request = compute_post_request(SERVER_IP, COLLECTIONS_ROOT_PATH, CONTENT_TYPE_JSON,
                                                 payload, (char *)session_cookie.c_str(), (char *)user_jwt.c_str());

            send_to_server(connection, request);
            char *response = receive_from_server(connection);

            handler_add_collection(response, movie_ids, session_cookie, user_jwt, connection);
        }
        else if (command == "delete_collection")
        {
            string collection_id;
            cout << "id=";
            getline(cin, collection_id);

            if (!validate_id(collection_id))
            {
                close_connection(connection);
                continue;
            }

            string complete_delete_collection_path = COLLECTIONS_ROOT_PATH + string("/") + collection_id;
            char *request = compute_delete_request(SERVER_IP, (char *)complete_delete_collection_path.c_str(),
                                                   (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_delete_collection(response);
        }
        else if (command == "add_movie_to_collection")
        {
            string collection_id, movie_id;
            cout << "collection_id=";
            getline(cin, collection_id);
            cout << "movie_id=";
            getline(cin, movie_id);

            if (!validate_id(collection_id) || !validate_id(movie_id))
            {
                close_connection(connection);
                continue;
            }

            nlohmann::json payload = nlohmann::json::object();
            payload["id"] = stoi(movie_id);

            string complete_add_movie_to_collection_path = COLLECTIONS_ROOT_PATH + string("/") + collection_id + string("/movies");
            char *request = compute_post_request(SERVER_IP, (char *)complete_add_movie_to_collection_path.c_str(),
                                                 CONTENT_TYPE_JSON, payload,
                                                 (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_add_movie_to_collection(response);
        }
        else if (command == "delete_movie_from_collection")
        {
            string collection_id, movie_id;
            cout << "collection_id=";
            getline(cin, collection_id);
            cout << "movie_id=";
            getline(cin, movie_id);

            if (!validate_id(collection_id) || !validate_id(movie_id))
            {
                close_connection(connection);
                continue;
            }

            string complete_delete_movie_from_collection_path = COLLECTIONS_ROOT_PATH + string("/") + collection_id + string("/movies/") + movie_id;

            char *request = compute_delete_request(SERVER_IP, (char *)complete_delete_movie_from_collection_path.c_str(),
                                                   (char *)session_cookie.c_str(), (char *)user_jwt.c_str());
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_delete_movie_from_collection(response);
        }
        else if (command == "logout")
        {
            char *request = compute_get_request(SERVER_IP, LOGOUT_USER_PATH, (char *)session_cookie.c_str(), NULL);
            send_to_server(connection, request);
            char *response = receive_from_server(connection);
            handler_logout_user(response);
            session_cookie.clear();
            user_jwt.clear();
        }
        else if (command == "exit")
        {
            close_connection(connection);
            break;
        }

        close_connection(connection);
    }

    return 0;
}