// Car Parking Management System - local C++ state server
// Build in Dev-C++ (MinGW): add linker option -lws2_32
// Keep this EXE, parking_dashboard_connected.html, and parking_data.json in one folder.

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

#pragma comment(lib, "Ws2_32.lib")
using namespace std;

static const int PORT = 8080;
static const char* HTML_FILE = "parking_dashboard_connected.html";
static const char* DATA_FILE = "parking_data.json";

string readFile(const char* name) {
    ifstream f(name, ios::binary);
    if (!f) return "";
    ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

bool writeFile(const char* name, const string& data) {
    ofstream f(name, ios::binary | ios::trunc);
    if (!f) return false;
    f.write(data.c_str(), static_cast<streamsize>(data.size()));
    return f.good();
}

bool sendAll(SOCKET s, const string& data) {
    size_t sent = 0;
    while (sent < data.size()) {
        int n = send(s, data.c_str() + sent, static_cast<int>(data.size() - sent), 0);
        if (n == SOCKET_ERROR || n == 0) return false;
        sent += static_cast<size_t>(n);
    }
    return true;
}

string makeResponse(int status, const string& reason, const string& type, const string& body) {
    ostringstream out;
    out << "HTTP/1.1 " << status << " " << reason << "\r\n"
        << "Content-Type: " << type << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    return out.str();
}

void handleClient(SOCKET client) {
    string request;
    char buffer[8192];
    size_t headerEnd = string::npos;
    int contentLength = 0;

    // Read headers first, then exactly Content-Length bytes.
    while ((headerEnd = request.find("\r\n\r\n")) == string::npos) {
        int n = recv(client, buffer, sizeof(buffer), 0);
        if (n <= 0) return;
        request.append(buffer, n);
        if (request.size() > 1024 * 1024) return;
    }

    string headers = request.substr(0, headerEnd + 2);
    size_t cl = headers.find("Content-Length:");
    if (cl != string::npos) {
        cl += 15;
        while (cl < headers.size() && (headers[cl] == ' ' || headers[cl] == '\t')) cl++;
        contentLength = atoi(headers.c_str() + cl);
    }

    size_t bodyStart = headerEnd + 4;
    while (request.size() - bodyStart < static_cast<size_t>(contentLength)) {
        int n = recv(client, buffer, sizeof(buffer), 0);
        if (n <= 0) return;
        request.append(buffer, n);
    }

    istringstream firstLine(request.substr(0, request.find("\r\n")));
    string method, path, version;
    firstLine >> method >> path >> version;

    string response;
    if (method == "GET" && (path == "/" || path == "/parking_dashboard_connected.html")) {
        string page = readFile(HTML_FILE);
        if (page.empty())
            response = makeResponse(404, "Not Found", "text/plain; charset=utf-8",
                "Dashboard HTML file not found. Keep it beside the server EXE.");
        else
            response = makeResponse(200, "OK", "text/html; charset=utf-8", page);
    }
    else if (method == "GET" && path == "/api/state") {
        string data = readFile(DATA_FILE);
        if (data.empty()) data = "{\"token\":1000,\"cars\":[],\"hist\":[],\"bookings\":[],\"bk\":2000,\"n\":30,\"rate\":20,\"adv\":20,\"phone\":\"\"}";
        response = makeResponse(200, "OK", "application/json; charset=utf-8", data);
    }
    else if (method == "POST" && path == "/api/state") {
        string body = request.substr(bodyStart, static_cast<size_t>(contentLength));
        // Basic JSON shape check before saving. Full feature rules remain in the dashboard.
        size_t first = body.find_first_not_of(" \t\r\n");
        size_t last = body.find_last_not_of(" \t\r\n");
        bool looksLikeJson = first != string::npos && body[first] == '{' && body[last] == '}';
        if (!looksLikeJson) {
            response = makeResponse(400, "Bad Request", "application/json; charset=utf-8",
                "{\"ok\":false,\"error\":\"Invalid JSON object\"}");
        } else if (!writeFile(DATA_FILE, body)) {
            response = makeResponse(500, "Internal Server Error", "application/json; charset=utf-8",
                "{\"ok\":false,\"error\":\"Could not save parking_data.json\"}");
        } else {
            response = makeResponse(200, "OK", "application/json; charset=utf-8", "{\"ok\":true}");
        }
    }
    else {
        response = makeResponse(404, "Not Found", "text/plain; charset=utf-8", "Not found");
    }

    sendAll(client, response);
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) {
        cout << "Could not create server socket." << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // local computer only
    address.sin_port = htons(PORT);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
        cout << "Port 8080 is busy or could not be opened." << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    if (listen(server, SOMAXCONN) == SOCKET_ERROR) {
        cout << "Could not start listening." << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "========================================" << endl;
    cout << " CAR PARKING MANAGEMENT SYSTEM SERVER" << endl;
    cout << "========================================" << endl;
    cout << "Open this in your browser:" << endl;
    cout << "http://127.0.0.1:8080" << endl;
    cout << "Keep this window open while using GUI." << endl;
    cout << "Press Ctrl+C to stop the server." << endl << endl;

    while (true) {
        SOCKET client = accept(server, NULL, NULL);
        if (client == INVALID_SOCKET) continue;
        handleClient(client);
        closesocket(client);
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
