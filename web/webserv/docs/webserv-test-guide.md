# Webserv — Test Checklist (with step-by-step instructions)

This list was derived by reading the actual source (config parser, Router,
FileServer, CgiHandler, HttpServer, SocketManager); each item explains
**what** to test, **why** it matters, and **exactly how** to run it,
step by step. Assumes the binary is built (`make`) and default config
listens on `127.0.0.1:8080` / `127.0.0.1:8081` (see `config/default.config`).

---

## 1. Config Parsing (`ConfigFile.cpp`)

- [ ] **Normal startup with a valid config**
  *Why:* `_parseServer`/`_parseLocation` are token-based; one bracket-counting
  bug can silently corrupt the whole config.
  *How:*
  1. `cd webserv && make`
  2. `./webserv config/default.config`
  3. Check stdout: it should print `"Parsed N server blocks."` with the
     correct N (count the `server {}` blocks in the file yourself first).

- [ ] **Same `host:port` bound by more than one server block**
  (`default.config` defines port 8080 twice, under different
  `server_name`s).
  *Why:* `main.cpp` only binds a `host:port` once (`boundEndpoints.insert()`
  dedupe) — but that could also mean the second block with that port is
  silently ignored. Need to confirm whether virtual hosting (same port,
  different `server_name`) actually works or is silently dropped.
  *How:*
  1. Start the server with `default.config`.
  2. In another terminal: `curl -H "Host: site-b" http://127.0.0.1:8080/`
  3. Then: `curl -H "Host: localhost" http://127.0.0.1:8080/`
  4. Compare which content/server block actually answered each request.

- [ ] **Multiple `listen` directives in one block**
  (`default.config`'s third server has `listen 8080; listen 8081;`)
  *How:*
  1. Start the server.
  2. `curl http://127.0.0.1:8080/` and `curl http://127.0.0.1:8081/`
  3. Both should get a response from that same server block.

- [ ] **Missing required field** (e.g. a server block with no `listen`)
  *How:*
  1. Copy `config/default.config` to `/tmp/no-listen.conf`, delete a
     `listen` line.
  2. Run `./webserv /tmp/no-listen.conf`.
  3. Check the exit code (`echo $?`) and the stderr message.

- [ ] **Malformed config** (missing `;`, unmatched `{`, unknown directive)
  — the server must **never crash**, only exit with a clear error.
  *Why:* `ConfigFile`'s constructor throws `std::exception`, caught in
  `main.cpp` — but an out-of-bounds index inside the tokenizer/parser could
  still segfault if `.at()` isn't used consistently.
  *How:*
  1. Create several broken configs manually, one variant at a time:
     - `server { listen 8080` (unclosed brace)
     - `location /foo { }` (location block outside any server)
     - `client_max_body_size abc;` (non-numeric value)
  2. Run `./webserv <broken-config>` for each and confirm:
     - process exits (doesn't hang or crash — check with `echo $?`, should
       not be 139/SIGSEGV code),
     - a human-readable error is printed.

- [ ] **`client_max_body_size` unit suffixes (K/M/G)**
  *How:*
  1. Edit a test config, set `client_max_body_size 1K;` on a POST-enabled
     location.
  2. Generate an exactly-1024-byte file: `head -c 1024 /dev/urandom > /tmp/1024.bin`
  3. `curl -X POST --data-binary @/tmp/1024.bin http://127.0.0.1:8080/upload`
     → should succeed (200/201).
  4. Generate 1025 bytes: `head -c 1025 /dev/urandom > /tmp/1025.bin`
  5. Same POST → should now get `413 Payload Too Large`.

- [ ] **Invalid `error_page` code** (e.g. `error_page 999 /foo.html;`)
  *How:* add this line to a location, start the server, see if it's
  rejected at startup or silently ignored at request time.

- [ ] **Multiple CGI extensions in the same location**
  (`.py` and `.php` both mapped in `default.config`'s `/cgi-bin`)
  *How:*
  1. `curl http://127.0.0.1:8080/cgi-bin/echo.py`
  2. `curl http://127.0.0.1:8080/cgi-bin/test.php`
  3. Confirm each is routed to its own interpreter (check output content —
     Python output vs PHP output should look distinctly different).

---

## 2. Basic HTTP Request/Response Validation (`validRequest.cpp`, `request.cpp`)

- [ ] **Valid GET/POST/DELETE** → normal 2xx behavior.
  *How:* `curl -v http://127.0.0.1:8080/`, `curl -v -X POST ...`,
  `curl -v -X DELETE http://127.0.0.1:8080/files/todelete.txt`.

- [ ] **Unsupported method** (`PUT`, `PATCH`, random word)
  *Why:* `validMethod()` only accepts GET/POST/DELETE and returns 400 —
  worth checking whether it *should* be 405 per RFC/subject instead.
  *How:* `curl -v -X PUT http://127.0.0.1:8080/` and read the status line.

- [ ] **Empty method / empty URL**
  *How:* Use raw `nc` since `curl` won't let you send a malformed line:
  ```
  printf ' HTTP/1.1\r\nHost: x\r\n\r\n' | nc 127.0.0.1 8080
  ```

- [ ] **URL not starting with `/`**
  *How:*
  ```
  printf 'GET foo HTTP/1.1\r\nHost: x\r\n\r\n' | nc 127.0.0.1 8080
  ```
  Expect 400.

- [ ] **Unsupported HTTP version** (`validHttpVersion()` only accepts the
  exact string `HTTP/1.1` — even `HTTP/1.0` clients are rejected; confirm
  this is the intended behavior for your subject).
  *How:*
  ```
  printf 'GET / HTTP/1.0\r\nHost: x\r\n\r\n' | nc 127.0.0.1 8080
  printf 'GET / HTTP/2.0\r\nHost: x\r\n\r\n' | nc 127.0.0.1 8080
  ```

- [ ] **Missing `Host` header** (just added in this project)
  *How:*
  ```
  printf 'GET / HTTP/1.1\r\nConnection: close\r\n\r\n' | nc 127.0.0.1 8080
  ```
  Expect 400.

- [ ] **Duplicate header** (e.g. two `Content-Length` lines) — `parseHeaders()`
  uses a `std::map`, so the last one silently wins.
  *How:*
  ```
  printf 'POST /upload HTTP/1.1\r\nHost: x\r\nContent-Length: 3\r\nContent-Length: 5\r\n\r\nabc' | nc 127.0.0.1 8080
  ```
  Observe which length the server actually used (does it wait for 5 bytes
  or stop at 3?).

- [ ] **Header line with no `:`** — `parseHeaders()` calls
  `line.find(':')`; if it returns `npos`, the subsequent `substr` calls
  could misbehave. This is a candidate crash point.
  *How:*
  ```
  printf 'GET / HTTP/1.1\r\nHost x\r\n\r\n' | nc 127.0.0.1 8080
  ```
  Confirm the server responds (400 or similar) instead of hanging or
  crashing — check `ps aux | grep webserv` right after to make sure the
  process is still alive.

- [ ] **Extremely long request line / header**
  *How:* `python3 -c "print('GET /' + 'A'*100000 + ' HTTP/1.1\r\nHost: x\r\n\r\n', end='')" | nc 127.0.0.1 8080`
  Confirm the server responds with an error (not an unbounded memory grow
  or hang).

- [ ] **LF-only line endings instead of CRLF**
  *How:*
  ```
  printf 'GET / HTTP/1.1\nHost: x\n\n' | nc 127.0.0.1 8080
  ```
  Confirm no hang (parser searches for `\r\n` specifically, so this should
  either fail cleanly or the request should never complete/timeout
  cleanly).

---

## 3. Static File Serving (`FileServer.cpp`)

- [ ] **GET an existing file** → 200 + correct `Content-Type`.
  *How:* `curl -v http://127.0.0.1:8080/style.css` — check
  `Content-Type: text/css` in the response headers.

- [ ] **GET a non-existent file** → 404.
  *How:* `curl -v http://127.0.0.1:8080/does-not-exist.html`

- [ ] **Directory request with an `index` file present**
  *How:* `curl -v http://127.0.0.1:8080/` → should serve `index.html`.

- [ ] **`autoindex on`, directory listing**
  *How:*
  1. In a test config, set `autoindex on;` on a location pointing to a
     directory with a few files and no `index.html`.
  2. `curl http://127.0.0.1:8080/that-location/`
  3. Confirm the generated HTML lists the files, and that `.`/`..` (if
     shown) don't leak anything outside root.

- [ ] **`autoindex off`, no index file**
  *How:* same directory, `autoindex off;`, request it, note whether you
  get 403 or 404, then check that against your subject's expectations.

- [ ] **DELETE an existing file**
  *How:*
  1. `cp www/files/todelete.txt /tmp/backup.txt` (keep a copy)
  2. `curl -v -X DELETE http://127.0.0.1:8080/files/todelete.txt`
  3. `ls www/files/todelete.txt` → should be gone.
  4. Restore it afterward: `cp /tmp/backup.txt www/files/todelete.txt`

- [ ] **DELETE a non-existent file** → `curl -v -X DELETE http://127.0.0.1:8080/files/ghost.txt` → expect 404.

- [ ] **DELETE a directory** (`unlink()` fails on directories with EISDIR)
  *How:* `curl -v -X DELETE http://127.0.0.1:8080/files/` — confirm a
  clean error (403/500), not a crash; check the process is still running
  afterward.

- [ ] **Path traversal**
  *How, try each separately:*
  1. Plain: `curl -v "http://127.0.0.1:8080/../../etc/passwd"`
  2. URL-encoded: `curl -v "http://127.0.0.1:8080/..%2f..%2fetc/passwd"`
  3. Symlink attack: create a symlink inside the served root that points
     outside it (`ln -s /etc /home/claude/webserv/webserv/www/evil-link`),
     then `curl -v http://127.0.0.1:8080/evil-link/passwd`
  All three should be blocked (403/404), never returning file content
  from outside the configured root.

- [ ] **Location-level `root` override**
  *How:* `curl -v http://127.0.0.1:8080/images/` and compare against the
  `/` location's root — confirm it's reading from the location-specific
  root, not the server-level one.

- [ ] **Method not allowed on a location**
  *How:* If `location /` only allows `GET`, run
  `curl -v -X POST http://127.0.0.1:8080/` → expect 405.

- [ ] **Redirects** (301/302/303/307/308)
  *How:*
  1. Add a `location` with `redirect_code 301; redirect_uri /new-place;`
  2. `curl -v http://127.0.0.1:8080/old-place` → check `Location:` header
     and status code.
  3. `curl -v -L http://127.0.0.1:8080/old-place` → confirm curl follows
     it and lands on the right final page.

---

## 4. Upload (`FileServer::handleUpload`)

- [ ] **Plain POST body upload**
  *How:*
  1. `curl -v -X POST --data-binary "hello world" http://127.0.0.1:8080/upload`
  2. Check `www/uploads/` for the new file and confirm its content matches
     exactly (`diff` against what you sent).

- [ ] **Multipart/form-data upload with a real file**
  *How:*
  1. `curl -v -F "file=@www/assets/ocean-pattern.svg" http://127.0.0.1:8080/upload`
  2. `diff www/assets/ocean-pattern.svg www/uploads/ocean-pattern.svg` (or whatever name it
     saved as) — must be byte-identical (binary integrity check).

- [ ] **Filename containing `..`**
  *How:* Build a raw multipart request by hand (curl won't let you inject
  a malicious filename easily) using `nc`:
  ```
  printf 'POST /upload HTTP/1.1\r\nHost: x\r\nContent-Type: multipart/form-data; boundary=X\r\nContent-Length: 123\r\n\r\n--X\r\nContent-Disposition: form-data; name="file"; filename="../../evil.txt"\r\n\r\nhi\r\n--X--\r\n' | nc 127.0.0.1 8080
  ```
  (Adjust `Content-Length` to match your actual body length.) Confirm the
  file is not written outside `upload_store`.

- [ ] **`upload_store` directory doesn't exist**
  *How:* point `upload_store` at a path that doesn't exist, restart, POST
  a file, confirm you get a clean error (not a crash) and check the
  process is still alive.

- [ ] **Re-uploading a file with the same name**
  *How:* upload the same filename twice, check whether the second
  overwrites the first or errors — just confirm the behavior is
  consistent, not corrupting data.

- [ ] **Upload exceeding `client_max_body_size`**
  *How:* (same as config test above) send a body 1 byte over the limit,
  confirm 413 and that the connection doesn't hang waiting for more data
  that will never matter.

---

## 5. CGI (`CgiHandler.cpp`, fork/exec section of `HttpServer.cpp`)

- [ ] **Simple GET CGI**
  *How:* `curl -v http://127.0.0.1:8080/cgi-bin/echo.py` — confirm the
  script's stdout became the HTTP body, with headers correctly separated.

- [ ] **POST with body to CGI**
  *How:* `curl -v -X POST --data "name=test" http://127.0.0.1:8080/cgi-bin/echo.py`
  — check the script actually receives the POST body on stdin (have the
  script echo `sys.stdin.read()` back, or check `www/cgi-bin/echo.py`'s
  existing behavior).

- [ ] **`.php` CGI**
  *How:* `curl -v http://127.0.0.1:8080/cgi-bin/test.php`. If
  `/usr/bin/php-cgi` isn't installed on your test machine, confirm the
  server returns 502/500 cleanly instead of crashing:
  `which php-cgi` first to know which case you're in.

- [ ] **CGI environment variables**
  *How:*
  1. Create `www/cgi-bin/printenv.py`:
     ```python
     #!/usr/bin/env python3
     import os
     print("Content-Type: text/plain\r\n\r")
     for k, v in sorted(os.environ.items()):
         print(f"{k}={v}")
     ```
  2. `chmod +x www/cgi-bin/printenv.py`
  3. `curl "http://127.0.0.1:8080/cgi-bin/printenv.py?foo=bar"`
  4. Confirm `REQUEST_METHOD`, `QUERY_STRING`, `PATH_INFO`, `SERVER_NAME`,
     `HTTP_HOST`, `CONTENT_LENGTH` (on POST) all show correct values.

- [ ] **CGI script missing / not executable**
  *How:* `curl -v http://127.0.0.1:8080/cgi-bin/does-not-exist.py` and
  separately `chmod -x www/cgi-bin/echo.py; curl ...; chmod +x www/cgi-bin/echo.py`
  (restore permissions after). Confirm a clean 500/502, no hang.

- [ ] **CGI infinite loop / timeout**
  *How:*
  1. Create `www/cgi-bin/hang.py`:
     ```python
     #!/usr/bin/env python3
     import time
     while True:
         time.sleep(1)
     ```
  2. `chmod +x www/cgi-bin/hang.py`
  3. `time curl -v http://127.0.0.1:8080/cgi-bin/hang.py` — should return
     around the 5-second timeout mark (`HttpServer.cpp` ~line 988), not
     hang forever.
  4. Right after, run `ps aux | grep hang.py` — the child process must be
     gone (no zombie/orphan left behind).

- [ ] **CGI producing a large response** (several MB)
  *How:*
  1. `www/cgi-bin/bigout.py`:
     ```python
     #!/usr/bin/env python3
     print("Content-Type: text/plain\r\n\r")
     print("A" * 5_000_000)
     ```
  2. `chmod +x` it, then `curl -o /tmp/out.txt http://127.0.0.1:8080/cgi-bin/bigout.py`
  3. Confirm `/tmp/out.txt` has the full expected size (`wc -c /tmp/out.txt`)
     — no truncation/deadlock from a full pipe buffer.

- [ ] **CGI exits early while the server is still writing a large body to
  its stdin** — this is the direct test for the SIGPIPE fix.
  *How:*
  1. `www/cgi-bin/earlyexit.py`:
     ```python
     #!/usr/bin/env python3
     import sys
     sys.exit(0)  # never reads stdin
     ```
  2. `chmod +x www/cgi-bin/earlyexit.py`
  3. `head -c 5000000 /dev/urandom > /tmp/big.bin`
  4. `curl -v -X POST --data-binary @/tmp/big.bin http://127.0.0.1:8080/cgi-bin/earlyexit.py`
  5. Immediately after: `ps aux | grep webserv` — the main server process
     must still be running. That request itself may error out (fine), but
     the server as a whole must not have crashed.
  6. Send a second, ordinary request right after
     (`curl http://127.0.0.1:8080/`) to confirm the server is still
     serving normally.

- [ ] **Unrecognized extension under `/cgi-bin`**
  *How:* `curl -v http://127.0.0.1:8080/cgi-bin/foo.sh` — note whether you
  get 403/404/500 and whether that's consistent with your subject's
  expectations.

- [ ] **CGI response with a `Status:` header**
  *How:*
  1. `www/cgi-bin/status404.py`:
     ```python
     #!/usr/bin/env python3
     print("Status: 404 Not Found\r\nContent-Type: text/plain\r\n\r")
     print("nope")
     ```
  2. `curl -v http://127.0.0.1:8080/cgi-bin/status404.py` — check whether
     the actual HTTP status line reflects 404 or is hardcoded to 200.

---

## 6. Error Pages / Status Code Behavior (`ErrorHandler.cpp`)

- [ ] **Every supported status code** (400, 403, 404, 405, 413, 500, 501,
  502, 503, 504) with and without a custom `error_page` configured.
  *How:* trigger each one directly (see corresponding tests above/below),
  compare the returned body against `www/errors/404.html` /
  `www/errors/50x.html` when a custom page is set, and against a sane
  built-in default when it isn't.

- [ ] **One `error_page` line mapping multiple codes**
  (`error_page 404 500 /errors/error.html;` in `default.config`'s third
  server)
  *How:* trigger a 404 and a 500 in that server block, confirm both
  return the same custom page.

- [ ] **Custom error page file itself missing**
  *How:* point `error_page 404` at a file that doesn't exist, request a
  missing resource, confirm the server falls back to 500 (or similar)
  instead of looping or crashing.

---

## 7. Concurrency / Non-blocking I/O (`EpollWrapper.cpp`, `SocketManager.cpp`)

- [ ] **Many simultaneous clients**
  *How:*
  ```
  ab -n 1000 -c 50 http://127.0.0.1:8080/
  ```
  or
  ```
  siege -c 50 -r 20 http://127.0.0.1:8080/
  ```
  Confirm 0% failed requests and reasonable response times; no request
  hangs indefinitely.

- [ ] **One slow client must not block others**
  *How:*
  1. Terminal A — open a raw connection and send the request byte-by-byte
     with delays:
     ```bash
     python3 - <<'EOF'
     import socket, time
     s = socket.create_connection(("127.0.0.1", 8080))
     req = b"GET / HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"
     for b in req:
         s.send(bytes([b]))
         time.sleep(0.5)
     print(s.recv(4096))
     EOF
     ```
  2. Terminal B — while A is still trickling bytes in, run
     `time curl http://127.0.0.1:8080/` and confirm it returns almost
     immediately, not waiting for A to finish.

- [ ] **Client that never sends the body**
  *How:*
  ```
  printf 'POST /upload HTTP/1.1\r\nHost: x\r\nContent-Length: 1000\r\n\r\n' | nc -q 30 127.0.0.1 8080
  ```
  Watch whether the connection is ever cleaned up server-side, or whether
  the server just waits forever consuming a slot (check for a general
  client idle-timeout; if there isn't one beyond the 5s CGI timeout,
  note that as a finding).

- [ ] **Client closes the connection before the response arrives**
  *How:* start a request with `curl` and `Ctrl+C` it mid-flight (or use
  `timeout 0.1 curl ...` against a slow endpoint like `hang.py`). Then
  check `lsof -p <server_pid> | wc -l` before and after doing this a
  few dozen times — the fd count should return to baseline, not keep
  growing (fd leak check).

- [ ] **fd hygiene inside CGI children**
  *How:* while a CGI script is executing (use `hang.py` from section 5 to
  get a window of time), find its PID (`ps aux | grep hang.py`) and run
  `lsof -p <cgi_pid>` — confirm it isn't holding the server's listening
  sockets or unrelated client fds open.

---

## 8. Keep-Alive / Chunked Transfer Encoding

- [ ] **Default HTTP/1.1 keep-alive**
  *How:*
  ```bash
  python3 - <<'EOF'
  import socket
  s = socket.create_connection(("127.0.0.1", 8080))
  s.send(b"GET / HTTP/1.1\r\nHost: x\r\n\r\n")
  print(s.recv(4096))
  s.send(b"GET /style.css HTTP/1.1\r\nHost: x\r\n\r\n")
  print(s.recv(4096))
  EOF
  ```
  Both requests should get a full response over the same socket, without
  the server closing it after the first.

- [ ] **`Connection: close`**
  *How:* same script but with `Connection: close\r\n` added — after
  `recv()` returns, a second `send()` on that socket should fail (broken
  pipe), confirming the server actually closed it.

- [ ] **`Transfer-Encoding: chunked` POST**
  *How:*
  1. `curl -v -X POST -H "Transfer-Encoding: chunked" --data-binary @www/assets/ocean-pattern.svg http://127.0.0.1:8080/upload`
     (curl auto-chunks when you force this header with a body)
  2. Or manually with `nc`:
     ```
     printf 'POST /upload HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n0\r\n\r\n' | nc 127.0.0.1 8080
     ```
  3. Confirm the uploaded file contains exactly `hello` (chunk framing
     correctly stripped).

- [ ] **Malformed/incomplete chunked body**
  *How:*
  ```
  printf 'POST /upload HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n' | nc -q 5 127.0.0.1 8080
  ```
  (no terminating `0\r\n\r\n` chunk) — confirm the server eventually gives
  up (timeout/error) rather than hanging forever.

- [ ] **Both `Content-Length` and `Transfer-Encoding` present**
  *How:*
  ```
  printf 'POST /upload HTTP/1.1\r\nHost: x\r\nContent-Length: 5\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n0\r\n\r\n' | nc 127.0.0.1 8080
  ```
  Note what happens — RFC says this should be rejected as ambiguous;
  document whatever the actual behavior is.

---

## 9. Crash Resistance / General Robustness

- [ ] **SIGPIPE from the client side**
  *How:*
  1. `curl -v http://127.0.0.1:8080/cgi-bin/bigout.py > /tmp/out.txt &`
  2. Immediately `kill %1` (or `Ctrl+C`) before it finishes downloading.
  3. `ps aux | grep webserv` — server must still be alive.
  4. `curl http://127.0.0.1:8080/` — must still respond normally.

- [ ] **Extreme/malformed `Content-Length`**
  *How, try each:*
  ```
  printf 'POST / HTTP/1.1\r\nHost: x\r\nContent-Length: -1\r\n\r\n' | nc 127.0.0.1 8080
  printf 'POST / HTTP/1.1\r\nHost: x\r\nContent-Length: abc\r\n\r\n' | nc 127.0.0.1 8080
  printf 'POST / HTTP/1.1\r\nHost: x\r\nContent-Length: 99999999999999999999\r\n\r\n' | nc 127.0.0.1 8080
  ```
  Confirm 400 (or similar), no crash, no integer-overflow-driven hang or
  huge memory allocation.

- [ ] **Random/fuzzed bytes**
  *How:*
  ```bash
  python3 - <<'EOF'
  import socket, os
  for _ in range(50):
      s = socket.create_connection(("127.0.0.1", 8080))
      s.send(os.urandom(200))
      try:
          print(s.recv(4096))
      except Exception as e:
          print("err:", e)
      s.close()
  EOF
  ```
  After running, confirm the server process is still alive
  (`ps aux | grep webserv`).

- [ ] **Rapid connect/write-a-few-bytes/disconnect loop**
  *How:*
  ```bash
  for i in $(seq 1 500); do
    printf 'G' | timeout 0.2 nc 127.0.0.1 8080
  done
  ```
  Then check `lsof -p <server_pid> | wc -l` — should not have grown
  compared to before the loop.

- [ ] **Full mandatory test suite under Valgrind**
  *How:*
  ```
  valgrind --leak-check=full --show-leak-kinds=all --trace-children=no ./webserv config/default.config
  ```
  Then, from another terminal, run through sections 2–8 above (or at
  least a representative subset) while the server runs under valgrind,
  then stop the server with `Ctrl+C` and read the leak summary.
  `--trace-children=no` keeps forked CGI processes out of the report so
  you can tell server-side leaks apart from CGI-side ones.

---

## 10. Browser Testing (classic 42-subject requirement)

- [ ] **Browse the site in Chrome/Firefox**
  *How:* open `http://127.0.0.1:8080/` in a real browser, click around,
  confirm images (`www/assets/*`), CSS (`www/style.css`) all load.

- [ ] **Inspect response headers in DevTools**
  *How:* open the Network tab, reload, click a request, check
  `Content-Type`, `Content-Length`/`Transfer-Encoding`, `Connection` for
  consistency.

- [ ] **Upload a file through an actual HTML form**
  *How:*
  1. Create a local test page with:
     ```html
     <form method="POST" action="http://127.0.0.1:8080/upload" enctype="multipart/form-data">
       <input type="file" name="file">
       <button type="submit">Upload</button>
     </form>
     ```
  2. Open it in the browser, pick a file, submit.
  3. Confirm the file lands correctly in `www/uploads/` and its content is
     byte-identical to the original (`diff` the two).

- [ ] **404 page renders correctly in-browser**
  *How:* navigate to `http://127.0.0.1:8080/nope`, confirm
  `www/errors/404.html` displays properly (not just as raw text).

---

## Test Types — When to Use Which

1. **Manual/raw testing (`curl`, `nc`, `telnet`, small Python socket
   scripts)** — use whenever you need full control at the protocol level:
   missing headers, malformed request lines, chunked encoding, sending a
   request byte by byte. `nc`/raw sockets let you write arbitrary bytes to
   the TCP stream, which is the only reliable way to exercise the parser's
   edge cases. `curl -v` is best for realistic HTTP client behavior
   (redirect following, chunked encoding, multipart upload) where you
   don't need to break the protocol on purpose.

2. **Config variation testing** — restart the server with a deliberately
   broken or unusual config each time and read stdout/stderr; the goal is
   to confirm "the server never crashes on bad config, it always exits
   with a clear error."

3. **Browser testing** — to see real-world client behavior (parallel
   requests, keep-alive, caching headers, actual form submission); 42
   evaluators typically browse the site directly during defense too.

4. **Load/stress testing (`ab`, `siege`, `wrk`)** — to verify the
   concurrency and non-blocking I/O requirements. The goal isn't raw
   throughput — it's that **no request ever hangs forever** and the
   server doesn't crash under load. Running `siege` for an extended period
   can also surface fd/memory leaks over time.

5. **Fuzzing / malicious-input testing** — small hand-written
   Python/bash scripts sending random or deliberately malformed HTTP
   requests; the goal is to actively try to "break" the parser and
   confirm the server always either returns a correct 4xx or closes the
   connection safely. Path traversal and malicious upload filenames also
   fall in this category.

6. **Valgrind / resource-leak testing** — independent of functional
   correctness, this verifies a long-running server doesn't leak memory or
   file descriptors. The `fork()`/`pipe()`/`dup2()`-heavy CGI code path is
   the most likely leak source, so test it specifically (sections 5 and 9
   above) while valgrind is attached.

7. **Concurrency/timeout testing (hand-written scripts or `nc` simulating
   a slow client)** — this directly targets the "single `poll`/`epoll`
   loop for all I/O" and "server must never block" requirements. Unlike
   load testing, this measures **fairness** (one client can't starve
   another), not raw speed.

---

## Priority Order (When Preparing for Evaluation)

1. Crash scenarios (section 9) — a single crash can zero out the
   mandatory part on its own.
2. CGI early-exit / SIGPIPE test (section 5) — proves the fix made in
   this project actually closes the risk.
3. Path traversal and upload security (sections 3–4).
4. Config edge cases and browser testing.
5. Concurrency/timeout/valgrind — go deeper here if time remains.
