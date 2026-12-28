<?php

echo "<html>";
echo "<body>";

echo "<h1>PHP CGI TEST</h1>";

echo "<p>Method: ";
echo $_SERVER["REQUEST_METHOD"];
echo "</p>";

echo "<p>Server Software: ";
echo $_SERVER["SERVER_SOFTWARE"];
echo "</p>";

echo "<p>Query String: ";
echo $_SERVER["QUERY_STRING"];
echo "</p>";

echo "</body>";
echo "</html>";

?>
