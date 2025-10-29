#include <iostream>
#include <string>
#include "../include/cgi_helper.h"

int main() {
    // Send HTTP headers
    CGIHelper::sendHTMLHeader();
    
    // Page content
    std::string content = 
        "            <h1>Privacy Policy</h1>\n"
        "            <p>Use this page to detail your site's privacy policy.</p>\n";
    
    // Render the page with layout
    CGIHelper::renderPage("Privacy Policy", content);
    
    return 0;
}
