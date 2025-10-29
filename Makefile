# Makefile for C++ CGI Web Application

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I./include
SRCDIR = src
BINDIR = cgi-bin

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
# Generate target names: index.cpp -> cgi-bin/index.cgi
TARGETS = $(patsubst $(SRCDIR)/%.cpp,$(BINDIR)/%.cgi,$(SOURCES))

.PHONY: all clean install

all: $(BINDIR) $(TARGETS)

$(BINDIR):
	mkdir -p $(BINDIR)

$(BINDIR)/%.cgi: $(SRCDIR)/%.cpp include/cgi_helper.h
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -rf $(BINDIR)

install: all
	@echo "CGI programs built successfully in $(BINDIR)/"
	@echo "To deploy:"
	@echo "  1. Copy the $(BINDIR)/ directory to your web server's cgi-bin directory"
	@echo "  2. Ensure the .cgi files have execute permissions (chmod +x $(BINDIR)/*.cgi)"
	@echo "  3. Configure your web server to execute CGI scripts"

test: all
	@echo "Testing index.cgi..."
	@cd $(BINDIR) && ./index.cgi > /tmp/index.html && echo "Output saved to /tmp/index.html"
	@echo "\nTesting privacy.cgi..."
	@cd $(BINDIR) && ./privacy.cgi > /tmp/privacy.html && echo "Output saved to /tmp/privacy.html"
	@echo "\nTesting error.cgi..."
	@cd $(BINDIR) && QUERY_STRING="id=12345" ./error.cgi > /tmp/error.html && echo "Output saved to /tmp/error.html"
	@echo "\nAll tests completed successfully!"
