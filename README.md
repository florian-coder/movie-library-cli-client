# Movie Library CLI Client (C++)

A command-line (CLI) client written in C++ that interacts with a REST API for managing a movie library and user-owned collections. The application sends raw HTTP/1.1 requests over TCP sockets, handles authentication using **session cookies** and **JWT tokens**, parses JSON payloads with **nlohmann::json**, and prints consistent `SUCCESS:` / `ERROR:` messages for each command.

This project was implemented using the helper functions and request-building utilities (socket handling, buffering, and basic HTTP helpers), extended with command logic, validation, and response handlers.

---

## Table of Contents
- [Features](#features)
- [Project Structure](#project-structure)
- [Build & Run](#build--run)
- [Configuration](#configuration)
- [How It Works](#how-it-works)
- [Command Reference](#command-reference)
- [Authentication Flow](#authentication-flow)
- [Input Validation & Error Handling](#input-validation--error-handling)
- [Notes](#notes)

---

## Features
- Interactive REPL-style CLI: reads commands from stdin in a loop
- HTTP over sockets (no external HTTP client dependency)
- Authentication:
  - **session cookie** extracted from `Set-Cookie: session=...`
  - **JWT token** received from the `/library/access` endpoint
- Full movie management:
  - list movies, get movie details, add/update/delete movies
- Collections management:
  - list/get collections, create/delete collections
  - add/remove movies to/from collections
- Admin commands:
  - admin login/logout
  - add/list/delete users
- Clear and consistent output:
  - `SUCCESS: ...` on success
  - `ERROR: ...` on failure (often using the server-provided JSON error message)

---

## Project Structure

Based on the repository layout:

```

.
├── nlohmann/               # nlohmann::json library (vendored)
├── buffer.cpp
├── buffer.h                # Dynamic buffer used to read full HTTP responses
├── helper.cpp
├── helper.h                # Socket helpers: open/close/send/receive, message builder
├── requests.cpp
├── requests.h              # HTTP request builders + API constants (paths, server IP/port)
├── client.cpp              # Main CLI client: command loop + handlers
├── Makefile                # Build rules
└── README.md

````

### File responsibilities (high-level)
- **client.cpp**
  - stores `session_cookie` and `user_jwt`
  - reads commands and prompts for additional fields
  - builds requests, sends them, receives responses
  - runs command-specific handlers (parsing JSON + printing output)
- **requests.\***
  - builds GET/POST/PUT/DELETE HTTP requests (headers + JSON payload)
  - injects session cookie and/or JWT when available
- **helper.\***
  - TCP connection management and sending/receiving data
  - response reading based on `Content-Length`
- **buffer.\***
  - resizable buffer used to accumulate incoming response data
- **nlohmann/**
  - JSON parsing and serialization utilities

---

## Build & Run

### Using Makefile
```bash
make
./client
````

> If your Makefile outputs a differently named binary, run that binary instead.

### Manual compilation (fallback)

If you want to compile manually:

```bash
g++ -std=c++17 -Wall -Wextra client.cpp requests.cpp helper.cpp buffer.cpp -o client
./client
```

---

## Configuration

The server address and API paths are defined in `requests.h`:

* `SERVER_IP` (default: `63.32.125.183`)
* `SERVER_PORT` (default: `8081`)

If you need to change the server, update these values and rebuild.

---

## How It Works

The client runs an infinite `while` loop:

1. **Opens a new TCP connection** to the server at the start of each iteration.
2. Reads a command from stdin.
3. If the command is recognized:

   * prompts the user for required fields (e.g., username/password, IDs, movie details)
   * validates input when applicable
   * constructs the HTTP request (URL parameters and/or JSON payload)
   * sends the request and waits for the response
   * calls the appropriate handler to parse the response and print output
4. **Closes the TCP connection** at the end of the iteration.
5. `exit` breaks the loop and terminates the program.

All handlers follow the same principle:

* inspect status line (e.g., `200 OK`, `201 CREATED`, `401 UNAUTHORIZED`, etc.)
* parse JSON body when needed
* print a clear `SUCCESS:` or `ERROR:` message

---

## Command Reference

### Admin commands

* `login_admin`
  Prompts:

  * `username=`
  * `password=`
    Stores/overwrites the **session cookie** extracted from the server response.

* `add_user`
  Prompts:

  * `username=`
  * `password=`
    Requires a valid admin session cookie.

* `get_users`
  Lists all users (requires admin session cookie).

* `delete_user`
  Prompts:

  * `username=`
    Requires admin session cookie.

* `logout_admin`
  Clears:

  * session cookie
  * JWT token

### User authentication & access

* `login`
  Prompts:

  * `admin_username=`
  * `username=`
  * `password=`
    Stores/overwrites the **session cookie**.

* `get_access`
  Requests library access and stores the **JWT token** (used for protected routes).

* `logout`
  Clears:

  * session cookie
  * JWT token

### Movies

> Most movie endpoints require a valid **JWT token**.

* `get_movies`
  Lists movies as `#id title`.

* `get_movie`
  Prompts:

  * `id=`
    Prints detailed fields (title/year/description/rating).

* `add_movie`
  Prompts:

  * `title=`
  * `year=`
  * `description=`
  * `rating=`
    Sends JSON payload and expects `201 CREATED` on success.

* `update_movie`
  Prompts:

  * `id=`
  * `title=`
  * `year=`
  * `description=`
  * `rating=`
    Sends PUT with JSON payload.

* `delete_movie`
  Prompts:

  * `id=`

### Collections

> Collections are also protected by JWT.

* `get_collections`
  Lists collections as `#id: title`.

* `get_collection`
  Prompts:

  * `id=`
    Prints collection details and included movies.

* `add_collection`
  Prompts:

  * `title=`
  * `num_movies=`
  * `movie_id[i]=` for each movie
    **Special logic**:
  * first checks each movie exists via `GET /movies/:id`
  * if all exist → creates the collection
  * on success, extracts `collectionId` from response and adds movies with:

    * `POST /collections/:collectionId/movies`

* `delete_collection`
  Prompts:

  * `id=`

* `add_movie_to_collection`
  Prompts:

  * `collection_id=`
  * `movie_id=`

* `delete_movie_from_collection`
  Prompts:

  * `collection_id=`
  * `movie_id=`

### Exit

* `exit`
  Closes the connection and terminates the program.

---

## Authentication Flow

This client uses two authentication mechanisms provided by the server:

1. **Session cookie**

   * Received on successful login (admin or user)
   * Extracted from the `Set-Cookie: session=...` header
   * Sent in subsequent requests as:

     * `Cookie: session=<value>`

2. **JWT token**

   * Received after calling `get_access`
   * Stored locally and sent as:

     * `Authorization: Bearer <token>`
   * Required for protected library operations (movies/collections)

`logout` and `logout_admin` clear both the cookie and JWT to prevent further access.

---

## Input Validation & Error Handling

Implemented validations:

* Username and password:

  * must not be empty
  * must not contain spaces
* Numeric fields:

  * IDs must be valid integers
  * `year` must be an integer
  * `rating` must be a number
  * `num_movies` must be a valid non-negative integer

Error handling strategy:

* Handlers check HTTP status codes and print:

  * `SUCCESS: ...` for successful outcomes
  * `ERROR: ...` for failures
* When the server returns an error JSON payload, the client often prints the server-provided message (`error` field) for clarity.

---

## Notes

* JSON parsing and payload building are done using **nlohmann::json**, which simplifies serialization/deserialization and type conversions.
* Networking is done using POSIX sockets (`open_connection`, `send_to_server`, `receive_from_server`).
* The client opens and closes the TCP connection on each command iteration by design (simple and predictable interaction model).

---

```

