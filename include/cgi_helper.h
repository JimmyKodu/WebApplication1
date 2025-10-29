#ifndef CGI_HELPER_H
#define CGI_HELPER_H

#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <cstdlib>
#include <cstdio>

class CGIHelper {
public:
    // Send HTTP headers
    static void sendHTMLHeader() {
        std::cout << "Content-Type: text/html; charset=UTF-8\r\n\r\n";
    }
    
    // Get environment variable safely
    static std::string getEnv(const char* name) {
        const char* value = std::getenv(name);
        return value ? std::string(value) : std::string("");
    }
    
    // Parse query string
    static std::map<std::string, std::string> parseQueryString(const std::string& query) {
        std::map<std::string, std::string> params;
        std::stringstream ss(query);
        std::string pair;
        
        while (std::getline(ss, pair, '&')) {
            size_t pos = pair.find('=');
            if (pos != std::string::npos) {
                std::string key = urlDecode(pair.substr(0, pos));
                std::string value = urlDecode(pair.substr(pos + 1));
                params[key] = value;
            }
        }
        
        return params;
    }
    
    // URL decode
    static std::string urlDecode(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.length(); i++) {
            if (str[i] == '+') {
                result += ' ';
            } else if (str[i] == '%' && i + 1 < str.length() - 1) {
                int value;
                std::sscanf(str.substr(i + 1, 2).c_str(), "%x", &value);
                result += static_cast<char>(value);
                i += 2;
            } else {
                result += str[i];
            }
        }
        return result;
    }
    
    // Generate HTML page with layout
    static void renderPage(const std::string& title, const std::string& content) {
        std::cout << "<!DOCTYPE html>\n"
                  << "<html lang=\"en\">\n"
                  << "<head>\n"
                  << "    <meta charset=\"UTF-8\">\n"
                  << "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
                  << "    <title>" << title << " - WebApplication1</title>\n"
                  << "    <link rel=\"stylesheet\" href=\"https://cdn.jsdelivr.net/npm/bootstrap@5.1.3/dist/css/bootstrap.min.css\">\n"
                  << "    <style>\n"
                  << "        html { font-size: 14px; }\n"
                  << "        @media (min-width: 768px) { html { font-size: 16px; } }\n"
                  << "        .btn:focus, .btn:active:focus, .btn-link.nav-link:focus, .form-control:focus, .form-check-input:focus {\n"
                  << "            box-shadow: 0 0 0 0.1rem white, 0 0 0 0.25rem #258cfb;\n"
                  << "        }\n"
                  << "        html { position: relative; min-height: 100%; }\n"
                  << "        body { margin-bottom: 60px; }\n"
                  << "    </style>\n"
                  << "</head>\n"
                  << "<body>\n"
                  << "    <header>\n"
                  << "        <nav class=\"navbar navbar-expand-sm navbar-toggleable-sm navbar-light bg-white border-bottom box-shadow mb-3\">\n"
                  << "            <div class=\"container-fluid\">\n"
                  << "                <a class=\"navbar-brand\" href=\"index.cgi\">WebApplication1</a>\n"
                  << "                <button class=\"navbar-toggler\" type=\"button\" data-bs-toggle=\"collapse\" data-bs-target=\".navbar-collapse\" aria-controls=\"navbarSupportedContent\"\n"
                  << "                        aria-expanded=\"false\" aria-label=\"Toggle navigation\">\n"
                  << "                    <span class=\"navbar-toggler-icon\"></span>\n"
                  << "                </button>\n"
                  << "                <div class=\"navbar-collapse collapse d-sm-inline-flex justify-content-between\">\n"
                  << "                    <ul class=\"navbar-nav flex-grow-1\">\n"
                  << "                        <li class=\"nav-item\">\n"
                  << "                            <a class=\"nav-link text-dark\" href=\"index.cgi\">Home</a>\n"
                  << "                        </li>\n"
                  << "                        <li class=\"nav-item\">\n"
                  << "                            <a class=\"nav-link text-dark\" href=\"privacy.cgi\">Privacy</a>\n"
                  << "                        </li>\n"
                  << "                    </ul>\n"
                  << "                </div>\n"
                  << "            </div>\n"
                  << "        </nav>\n"
                  << "    </header>\n"
                  << "    <div class=\"container\">\n"
                  << "        <main role=\"main\" class=\"pb-3\">\n"
                  << content
                  << "        </main>\n"
                  << "    </div>\n"
                  << "    <footer class=\"border-top footer text-muted\">\n"
                  << "        <div class=\"container\">\n"
                  << "            &copy; 2025 - WebApplication1 - <a href=\"privacy.cgi\">Privacy</a>\n"
                  << "        </div>\n"
                  << "    </footer>\n"
                  << "    <script src=\"https://cdn.jsdelivr.net/npm/bootstrap@5.1.3/dist/js/bootstrap.bundle.min.js\"></script>\n"
                  << "</body>\n"
                  << "</html>\n";
    }
};

#endif // CGI_HELPER_H
