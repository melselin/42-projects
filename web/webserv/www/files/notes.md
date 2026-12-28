# /files

Static, read-only-by-intent sample folder for the autoindex demo.

- `/files/` → this folder (`./www/files`), pre-placed demo files.
- `/upload/` → a *different* folder (`./www/uploads`), populated by
  whatever you POST to the upload form on the homepage.

Both locations have `autoindex on`, so both render a directory
listing in the same style — that's why they can look like the same
feature at a glance even though they point at different folders.
