#!/usr/bin/env python3
import os

print("Content-Type: text/plain")
print()
print("webserv CGI echo")
print("REQUEST_METHOD=" + os.getenv("REQUEST_METHOD", ""))
print("QUERY_STRING=" + os.getenv("QUERY_STRING", ""))
print("SCRIPT_FILENAME=" + os.getenv("SCRIPT_FILENAME", ""))
print("PATH_INFO=" + os.getenv("PATH_INFO", ""))
print("SERVER_NAME=" + os.getenv("SERVER_NAME", ""))
print("SERVER_PORT=" + os.getenv("SERVER_PORT", ""))
