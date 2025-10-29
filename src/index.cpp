#include <iostream>
#include <string>
#include "../include/cgi_helper.h"

int main() {
    // Send HTTP headers
    CGIHelper::sendHTMLHeader();
    
    // Page content
    std::string content = 
        "            <div class=\"text-center\">\n"
        "                <h1 class=\"display-4\">Welcome</h1>\n"
        "                <p>Learn about <a href=\"https://learn.microsoft.com/aspnet/core\">building Web apps with ASP.NET Core</a>.</p>\n"
        "            </div>\n";
    
    // Render the page with layout
    CGIHelper::renderPage("Home Page", content);
    
    return 0;
}
