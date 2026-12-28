#!/usr/bin/env python3
# Bonus demo: a CGI script that reads and sets its own cookie, independent
# of webserv's built-in session_id cookie (see /session-demo). Shows that
# the Cookie header a client sends is available to CGI via HTTP_COOKIE,
# and that a CGI script's own Set-Cookie header reaches the browser.
import os

raw_cookie = os.getenv("HTTP_COOKIE", "")
cookies = {}
for part in raw_cookie.split(";"):
    part = part.strip()
    if not part or "=" not in part:
        continue
    key, value = part.split("=", 1)
    cookies[key] = value

visits = int(cookies.get("cgi_visits", "0")) + 1

print("Content-Type: text/html; charset=utf-8")
print("Set-Cookie: cgi_visits=%d; Path=/cgi-bin/; Max-Age=3600" % visits)
print()
print("<!DOCTYPE html><html><head><title>CGI cookie demo</title></head><body>")
print("<h1>CGI cookie demo</h1>")
print("<p>This page is served by a Python CGI script (cookie_test.py).</p>")
print("<p>Raw Cookie header seen by the script: <code>%s</code></p>" % (raw_cookie or "(none)"))
print("<p>cgi_visits cookie value before this request: %d</p>" % (visits - 1))
print("<p>Reload this page to see the counter increase.</p>")
print("</body></html>")
