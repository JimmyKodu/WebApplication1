#include <iostream>
#include <string>
#include <cstdlib>
#include "../include/cgi_helper.h"

int main() {
    // Send HTTP headers
    CGIHelper::sendHTMLHeader();
    
    // Get request ID from query string or generate one
    std::string queryString = CGIHelper::getEnv("QUERY_STRING");
    auto params = CGIHelper::parseQueryString(queryString);
    
    std::string requestId = params.count("id") > 0 ? params["id"] : "unknown";
    
    // Page content
    std::string content = 
        "            <h1 class=\"text-danger\">Error.</h1>\n"
        "            <h2 class=\"text-danger\">An error occurred while processing your request.</h2>\n";
    
    if (!requestId.empty() && requestId != "unknown") {
        content += "            <p>\n"
                   "                <strong>Request ID:</strong> <code>" + requestId + "</code>\n"
                   "            </p>\n";
    }
    
    content += "            <h3>Development Mode</h3>\n"
               "            <p>\n"
               "                Swapping to <strong>Development</strong> environment will display more detailed information about the error that occurred.\n"
               "            </p>\n"
               "            <p>\n"
               "                <strong>The Development environment shouldn't be enabled for deployed applications.</strong>\n"
               "                It can result in displaying sensitive information from exceptions to end users.\n"
               "                For local debugging, enable the <strong>Development</strong> environment by setting the <strong>ASPNETCORE_ENVIRONMENT</strong> environment variable to <strong>Development</strong>\n"
               "                and restarting the app.\n"
               "            </p>\n";
    
    // Render the page with layout
    CGIHelper::renderPage("Error", content);
    
    return 0;
}
