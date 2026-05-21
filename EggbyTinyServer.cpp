// EggbyTinyServer.cpp : This file contains the 'main' function. Program execution begins and ends there.
// subscribe to goober the noob (@goober1337e)

/*
    Made in Release x64 mode with Visual Studio 2022 should be compatible with Windows 10 and 11.
    Make sure to run as admin if you want to use ports below 1024.

	This is a tiny HTTP file server designed for sandboxed environments.
	It serves files from a "Limbo" folder and has various security features to prevent abuse.

	C++ VERSION: C++17
	C++ LANGUAGE STANDARD: ISO C++17 STANDARD (/std:c++17)
    C LANGUAGE STANDARD: ISO C17 (2018) Standard (/std:c17)

	CONFORANCE MODE: on

    WINDOWS SDK VERSION: 10.0.19041.0

    NOTE:
	    -This code is for educational purposes and may not be suitable for production use. Always review and test code before deploying it in a real environment.
		-The server is designed to be simple and may not handle all edge cases or security concerns. Use with caution and consider additional hardening for sensitive environments.
		-The server serves files from the "Limbo" folder inside the "Main" directory. Make sure to place any files you want to serve in that folder.
		-The server supports basic commands through the console for managing banned IPs and hidden files, as well as shutting down and restarting the server.
		-Don't change the int main() function unless you know what you are doing, it contains important setup code for the server to run correctly.
		-Comments are preserved in the preprocessing stage, so they will be visible in the compiled binary. Avoid including sensitive information in comments if you plan to distribute the executable.
		-The server has a simple extension whitelist and blocks access to executable files by default for security reasons. You can modify the allowed extensions in the code if needed, but be cautious when allowing potentially dangerous file types.
		-Extension whitelist will not be moved to the config file as it is meant to be a hardcoded security feature. If you need to allow additional extensions, you will need to modify the source code and recompile.
		-This server is open source and can be modified to fit your needs. If you want to add features or improve security, feel free to fork the code and make changes. Always test your modifications thoroughly before using them in a production environment.
		-This server does not have internal firewalls or advanced security features, so it relies on proper configuration and management by the user to ensure it is not exposed to unnecessary risks. Always monitor your server and keep it updated with the latest security patches for your operating system.
		-Decompilation of this program is allowed, but comments preservation might not be guaranteed in all decompilers. Use a reputable decompiler that supports comment preservation if you want to analyze the code after compilation.
		-The server is independant and does not require any external libraries beyond the standard Windows API and C++ STL. This makes it easy to compile and run on any compatible Windows system without needing to install additional dependencies.
		-Beware that this program uses the Windows SDK Version 10, which is pretty old and might not be supported in the future. If you encounter issues with newer versions of Windows, consider updating the SDK version and making necessary code adjustments to ensure compatibility.
        -Don't try to run this program on x86 machines
		-This is a console app, not a WinUI program, so it will run in a command prompt window. Make sure to keep the console open while the server is running, as closing it will shut down the server.
		-The code is very simple if you do have some knowledge about C/C++, WinSock, and HTTP. If you are new to these topics, I recommend doing some research and learning about them to better understand how the server works and how to modify it if needed.
		-The funny thing is, this entire program is made in 1 single C++ file, so you might wanna sort them out later since im lazy to add comments for each section, but hey it works and is pretty small so who cares.
		-This thing does not use any kind of DLLs except the standard Windows provided ones, so it should be pretty portable across different Windows machines as long as they have the required SDK and runtime components installed.
		-If you paid for this you got scammed, this is open source and free to use, modify, and distribute. Always check the source code and license before paying for software, especially if it's something that can be easily created or found for free online.
        -Comments are cool lulz
		-Consider supporting me by reporting bugs or crashes, and there are no crash logs, wow, so just tell me what you did before the crash and I'll try to fix it. You can also support me by sharing this project with others who might find it useful or interesting. If you want to contribute code or improvements, feel free to fork the repository and submit pull requests. I'm open to suggestions and contributions from the community to make this server better and more secure.
        -Is this comment a paragraph dawg?
		-I don't think this server will end well since its literally doing single-threaded or multi-threaded, i just don't care, if you want to make it better go ahead, but for now this is just a fun project I made in my free time and I'm happy with how it turned out. It's not meant to be a high-performance server, just a simple and educational example of how to create a basic HTTP file server in C++ using WinSock.
		-Sockets programming can be tricky, especially when it comes to handling multiple clients and ensuring proper cleanup of resources. This server uses a simple approach to manage active connections and timeouts, but it may not be suitable for high-traffic scenarios or production use without further enhancements and optimizations.
		-Memory leaks are possible, it is impossible to make them not appearing, so when editting the program be careful and try to avoid them, but if you do find some, feel free to report them so I can fix them, or even better, submit a pull request with the fix. Always use tools like Valgrind or Visual Studio's built-in memory profiler to check for leaks and ensure your code is clean and efficient.
		-Again, this program DOES NOT comes with any DLLs, if it does, it is suspicious, i dont think adding DLLs is going to do anything for this program, that DLL can be a virus, so be careful when downloading and running executables from the internet, always check the source code and compile it yourself if possible to ensure there are no hidden malicious components. If you do need to use a precompiled version, make sure to scan it with a reputable antivirus program and only download from trusted sources.
		-C/C++ memory managing is tricky, and it might turn into witchcraft if your not careful, so be careful when modifying the code, and always test your changes thoroughly to ensure they don't introduce new bugs or security vulnerabilities. If you're new to C/C++, I recommend learning about pointers, memory allocation, and best practices for managing resources to avoid common pitfalls like memory leaks and buffer overflows.
		-Undefined behavior is a thing in C/C++, so be careful when modifying the code, and always test your changes thoroughly to ensure they don't introduce new bugs or security vulnerabilities. If you're new to C/C++, I recommend learning about undefined behavior and how to avoid it to ensure your code is safe and reliable.
		-nullptr is scary, but it is actually just a null pointer literal, so it's not that bad, but be careful when using it in comparisons and assignments to ensure you're not accidentally introducing bugs or undefined behavior. Always use nullptr instead of NULL or 0 for better type safety and clarity in your code.
		-0 in C/C++ is not like 0 in other languages, it can be used as a null pointer constant, but it can also be used as an integer literal, so be careful when using it in comparisons and assignments to ensure you're not accidentally introducing bugs or undefined behavior. Always use nullptr instead of 0 for better type safety and clarity in your code when dealing with pointers.
		-Sockets can also become buggy especially on weaker Internet Chips/Cards, so if you encounter any issues with connections dropping or timeouts, consider adjusting the SOCKET_TIMEOUT constant or implementing additional error handling and retry logic to improve stability.
		-More things, this program is badly documented, so if you want to understand how it works, you will need to read the code and maybe add your own comments to it, but I think it's pretty straightforward if you have some experience with C++ and WinSock programming. The main function sets up the server, creates necessary directories and files, and then enters a loop to accept incoming connections and handle requests. The ConsoleCommandThread function allows you to manage the server through console commands while it's running.
		-You gotta build this in Release x64 mode, since the code was never meant for x86 mode, its not ok to compile it in x86, but compiling in x64 is fine, and make sure to use the right Windows SDK version as well, otherwise you might encounter compatibility issues or missing functions when running the server on different versions of Windows.
		-This program is not meant to be backward compatible with older versions of Windows, it is designed to run on Windows 10 and 11 with the specified SDK version. If you try to run it on older versions of Windows, you may encounter compatibility issues or missing functions that could prevent the server from running properly. Always test your server on the target operating system to ensure it works as expected.
		-Always try to use another port other than 8080 for better security, since 8080 is a common port for development servers and might be targeted by automated attacks. Consider using a less common port to reduce the likelihood of unauthorized access attempts.
		-Consider using ports like 25353 since its not common and also has 53 in it which is the DNS port, so it might be less likely to be targeted by automated attacks. Always check for open ports on your system and choose one that is not commonly used to improve security.
		-Please do not file a ghost-report, basically a report with no useful information like "it doesn't work" or "it crashes", if you encounter any issues, please provide detailed information about what you did before the issue occurred, any error messages you received, and steps to reproduce the issue. This will help me understand the problem and work on a fix more efficiently. Ghost-reports are not helpful and can waste time for both the reporter and the developer trying to fix the issue.
		-Do not host big files as socket buffer size are limited and may cause buffer overflows or crashes, this server is meant for small files and testing purposes, if you need to serve large files, consider implementing chunked transfer encoding or using a more robust server solution that can handle large file transfers efficiently.
		-The socket buffer size is 4096 bytes by default, so if you try to serve files larger than that, you may encounter issues with incomplete transfers or crashes. Always test your server with the files you intend to serve to ensure it can handle them properly.
		-Rebuilding the same code with no changes wastes your time and can cause unnecessary wear on your hardware, so only rebuild the code when you have made changes that require recompilation. If you just want to run the existing executable, there's no need to rebuild the code unless you want to make modifications or improvements.
		-This server only accepts GET requests and does not support other HTTP methods like POST, PUT, DELETE, etc. If you need to handle additional HTTP methods, you will need to modify the code to parse and respond to those methods accordingly.
		-This program is made on an Intel Xeon E5-2689 v1, so it could behave differently on AMD or further chips, especially when it comes to handling multiple connections and performance. Always test your server on the target hardware to ensure it works as expected and can handle the expected load.

    UPCOMING FEATURES:
	    -Proxy support
		-Small DDoS protection improvements (rate limiting, SYN cookies, etc.)
		-Directory listing (with proper security measures to prevent abuse)
		-Auto-shutdown which can only be set thru the config file
        -Auto-pause after a certain time of inactivity
		-More detailed logging with log rotation and different log levels (info, warning, error)
*/

// =========================
// INCLUDES
// =========================

// Headers
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

// C++ STL
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <thread>
#include <set>

// Linker
#pragma comment(lib, "Ws2_32.lib")

// =========================
// NAMESPACES & GLOBALS
// =========================

namespace fs = std::filesystem;
std::set<std::string> hiddenFiles;
std::set<std::string> bannedIPs;

// =========================
// CONFIG
// =========================

const int DEFAULT_PORT = 8080;
const int SOCKET_TIMEOUT = 5000;
const int MAX_CONNECTIONS = 25;

bool running = true;

// =========================
// GLOBALS
// =========================

int activeConnections = 0;

fs::path currentPath;
fs::path mainFolder;
fs::path limboFolder;
fs::path configPath;
fs::path whitelistPath;

// =========================
// UTILITIES
// =========================

std::string GetLocalTime()
{
    auto now = std::chrono::system_clock::now();

    auto time =
        std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};

    localtime_s(&localTime, &time);

    std::stringstream ss;

    ss << std::put_time(
        &localTime,
        "%Y-%m-%d %H:%M:%S");

    return ss.str();
}

void ShowFatal(const std::string& msg)
{
    MessageBoxA(
        NULL,
        msg.c_str(),
        "Eggby Fatal Error",
        MB_OK | MB_ICONERROR);
}

void CreateRestartBat(const std::string& exeName)
{
    std::ofstream bat("restartParams.bat");

    bat <<
        "@echo off\n"
        "timeout /t 1 >nul\n"
        ".\\" << exeName << "\n";

    bat.close();
}

void ConsoleCommandThread(
    SOCKET serverSocket,
    const std::string& exeName)
{
    std::string cmd;

    while (running)
    {
        std::getline(std::cin, cmd);

        std::stringstream ss(cmd);

        std::string action;

        ss >> action;

        // =========================
        // BAN IP
        // =========================

        if (action == "ban-ip")
        {
            std::string ip;

            ss >> ip;

            if (!ip.empty())
            {
                bannedIPs.insert(ip);

                std::cout
                    << "[SYSTEM] Banned IP: "
                    << ip
                    << "\n";
            }
        }

        // =========================
        // UNBAN IP
        // =========================

        else if (action == "unban-ip")
        {
            std::string ip;

            ss >> ip;

            bannedIPs.erase(ip);

            std::cout
                << "[SYSTEM] Unbanned IP: "
                << ip
                << "\n";
        }

        // =========================
        // HIDE FILE
        // =========================

        else if (action == "hideFile")
        {
            std::string file;

            ss >> file;

            hiddenFiles.insert(file);

            std::cout
                << "[SYSTEM] Hidden file: "
                << file
                << "\n";
        }

        // =========================
        // UNHIDE FILE
        // =========================

        else if (action == "unhideFile")
        {
            std::string file;

            ss >> file;

            hiddenFiles.erase(file);

            std::cout
                << "[SYSTEM] Unhidden file: "
                << file
                << "\n";
        }

        // =========================
        // SHUTDOWN
        // =========================

        else if (action == "shutdown")
        {
            std::cout
                << "[SYSTEM] Shutting down...\n";

            running = false;

            closesocket(serverSocket);

            WSACleanup();

            ExitProcess(0);
        }

        // =========================
        // RESTART
        // =========================

        else if (action == "restart")
        {
            std::cout
                << "[SYSTEM] Restarting...\n";

            running = false;

            CreateRestartBat(exeName);

            ShellExecuteA(
                NULL,
                "open",
                "restartParams.bat",
                NULL,
                NULL,
                SW_HIDE);

            closesocket(serverSocket);

            WSACleanup();

            ExitProcess(0);
        }

        // =========================
        // HELP
        // =========================

        else if (action == "help")
        {
            std::cout
                << "Commands:\n"
                << "ban-ip <ip>\n"
                << "unban-ip <ip>\n"
                << "hideFile <file>\n"
                << "unhideFile <file>\n"
                << "shutdown\n"
                << "restart\n";
        }
    }
}

std::string Trim(const std::string& str)
{
    size_t first =
        str.find_first_not_of(" \t\r\n");

    if (first == std::string::npos)
    {
        return "";
    }

    size_t last =
        str.find_last_not_of(" \t\r\n");

    return str.substr(
        first,
        (last - first + 1));
}

// =========================
// FILE CREATION
// =========================

void CreateDefaultConfig()
{
    std::ofstream config(configPath);

    config
        << "# Eggby Configuration\n"
        << "ServerPort=8080\n"
        << "WhitelistEnabled=false\n"
        << "EnableLogging=true\n";

    config.close();
}

void CreateDefaultWhitelist()
{
    std::ofstream whitelist(whitelistPath);

    whitelist
        << "# Allowed IPs\n"
        << "127.0.0.1\n";

    whitelist.close();
}

// =========================
// CONFIG LOADER
// =========================

struct Config
{
    int port = DEFAULT_PORT;
    bool whitelistEnabled = false;
};

Config LoadConfig()
{
    Config cfg;

    std::ifstream file(configPath);

    std::string line;

    while (std::getline(file, line))
    {
        line = Trim(line);

        if (line.empty())
            continue;

        if (line[0] == '#')
            continue;

        size_t eq = line.find('=');

        if (eq == std::string::npos)
            continue;

        std::string key =
            Trim(line.substr(0, eq));

        std::string value =
            Trim(line.substr(eq + 1));

        if (key == "ServerPort")
        {
            cfg.port = std::stoi(value);
        }
        else if (key == "WhitelistEnabled")
        {
            std::transform(
                value.begin(),
                value.end(),
                value.begin(),
                ::tolower);

            cfg.whitelistEnabled =
                (value == "true");
        }
    }

    return cfg;
}

// =========================
// WHITELIST
// =========================

std::vector<std::string> LoadWhitelist()
{
    std::vector<std::string> ips;

    std::ifstream file(whitelistPath);

    std::string line;

    while (std::getline(file, line))
    {
        line = Trim(line);

        if (line.empty())
            continue;

        if (line[0] == '#')
            continue;

        ips.push_back(line);
    }

    return ips;
}

bool IsWhitelisted(
    const std::string& ip,
    const std::vector<std::string>& whitelist)
{
    return std::find(
        whitelist.begin(),
        whitelist.end(),
        ip) != whitelist.end();
}

// =========================
// HTTP
// =========================

void SendText(
    SOCKET socket,
    const std::string& status,
    const std::string& content)
{
    std::stringstream response;

    response
        << "HTTP/1.1 " << status << "\r\n"
        << "Content-Type: text/plain\r\n"
        << "Content-Length: "
        << content.size()
        << "\r\n\r\n"
        << content;

    std::string finalResponse =
        response.str();

    send(
        socket,
        finalResponse.c_str(),
        static_cast<int>(finalResponse.size()),
        0);
}

void SendFile(
    SOCKET socket,
    const fs::path& filePath)
{
    std::ifstream file(
        filePath,
        std::ios::binary);

    if (!file.is_open())
    {
        SendText(
            socket,
            "404 Not Found",
            "File not found");

        return;
    }

    std::stringstream buffer;

    buffer << file.rdbuf();

    SendText(
        socket,
        "200 OK",
        buffer.str());
}

// =========================
// MAIN
// =========================

int main()
{
    try
    {
        // =========================
        // PATH SETUP
        // =========================

        currentPath =
            fs::current_path();

        mainFolder =
            currentPath / "Main";

        limboFolder =
            mainFolder / "Limbo";

        configPath =
            mainFolder /
            "EggbyConfig.properties";

        whitelistPath =
            mainFolder /
            "Whitelist.eggby";

        // =========================
        // CREATE DIRECTORIES
        // =========================

        if (!fs::exists(mainFolder))
        {
            fs::create_directory(
                mainFolder);
        }

        if (!fs::exists(limboFolder))
        {
            fs::create_directory(
                limboFolder);
        }

        // =========================
        // CREATE CONFIG
        // =========================

        if (!fs::exists(configPath))
        {
            std::ofstream config(
                configPath);

            config
                << "# Eggby Configuration\n"
                << "ServerPort=8080\n"
                << "WhitelistEnabled=false\n"
                << "EnableLogging=true\n"
                << "AllowExecutableDownloads=false\n"
                << "AllowExecutablesAccess=false\n";

            config.close();
        }

        // =========================
        // CREATE WHITELIST
        // =========================

        if (!fs::exists(whitelistPath))
        {
            std::ofstream whitelist(
                whitelistPath);

            whitelist
                << "# Allowed IPs\n"
                << "127.0.0.1\n";

            whitelist.close();
        }

        // =========================
        // LOAD CONFIG
        // =========================

        Config config =
            LoadConfig();

        std::vector<std::string>
            whitelist =
            LoadWhitelist();

        // =========================
        // EXECUTABLE FLAGS
        // =========================

        bool allowExecutableDownloads =
            false;

        bool allowExecutablesAccess =
            false;

        {
            std::ifstream cfg(
                configPath);

            std::string line;

            while (std::getline(
                cfg,
                line))
            {
                line = Trim(line);

                size_t eq =
                    line.find('=');

                if (eq ==
                    std::string::npos)
                {
                    continue;
                }

                std::string key =
                    Trim(
                        line.substr(
                            0,
                            eq));

                std::string value =
                    Trim(
                        line.substr(
                            eq + 1));

                std::transform(
                    value.begin(),
                    value.end(),
                    value.begin(),
                    ::tolower);

                if (key ==
                    "AllowExecutableDownloads")
                {
                    allowExecutableDownloads =
                        (value == "true");
                }

                if (key ==
                    "AllowExecutablesAccess")
                {
                    allowExecutablesAccess =
                        (value == "true");
                }
            }
        }

        // =========================
        // WINSOCK STARTUP
        // =========================

        WSADATA wsaData;

        if (WSAStartup(
            MAKEWORD(2, 2),
            &wsaData) != 0)
        {
            ShowFatal(
                "WSAStartup failed.");

            return 1;
        }

        // =========================
        // CREATE SOCKET
        // =========================

        SOCKET serverSocket =
            socket(
                AF_INET,
                SOCK_STREAM,
                IPPROTO_TCP);

        if (serverSocket ==
            INVALID_SOCKET)
        {
            ShowFatal(
                "Socket creation failed.");

            WSACleanup();

            return 1;
        }

        // =========================
        // SERVER ADDRESS
        // =========================

        sockaddr_in serverAddr{};

        serverAddr.sin_family =
            AF_INET;

        serverAddr.sin_port =
            htons(config.port);

        serverAddr.sin_addr.s_addr =
            INADDR_ANY;

        // =========================
        // BIND
        // =========================

        if (bind(
            serverSocket,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr))
            == SOCKET_ERROR)
        {
            ShowFatal(
                "Bind failed.");

            closesocket(
                serverSocket);

            WSACleanup();

            return 1;
        }

        // =========================
        // LISTEN
        // =========================

        listen(
            serverSocket,
            SOMAXCONN);

        // =========================
        // COMMAND THREAD
        // =========================

        char exePath[MAX_PATH];

        GetModuleFileNameA(
            NULL,
            exePath,
            MAX_PATH);

        std::string exeName =
            fs::path(exePath)
            .filename()
            .string();

        std::thread commandThread(
            ConsoleCommandThread,
            serverSocket,
            exeName);

        commandThread.detach();

        // =========================
        // SERVER START
        // =========================

        std::cout
            << "Eggby server running on port "
            << config.port
            << "\n";

        // =========================
        // MAIN LOOP
        // =========================

        while (running)
        {
            sockaddr_in clientAddr{};

            int clientSize =
                sizeof(clientAddr);

            SOCKET clientSocket =
                accept(
                    serverSocket,
                    (sockaddr*)&clientAddr,
                    &clientSize);

            if (clientSocket ==
                INVALID_SOCKET)
            {
                continue;
            }

            // =========================
            // CONNECTION LIMIT
            // =========================

            if (activeConnections >=
                MAX_CONNECTIONS)
            {
                closesocket(
                    clientSocket);

                continue;
            }

            activeConnections++;

            // =========================
            // TIMEOUTS
            // =========================

            DWORD timeout =
                SOCKET_TIMEOUT;

            setsockopt(
                clientSocket,
                SOL_SOCKET,
                SO_RCVTIMEO,
                (const char*)&timeout,
                sizeof(timeout));

            setsockopt(
                clientSocket,
                SOL_SOCKET,
                SO_SNDTIMEO,
                (const char*)&timeout,
                sizeof(timeout));

            // =========================
            // CLIENT IP
            // =========================

            char ipBuffer[
                INET_ADDRSTRLEN];

            inet_ntop(
                AF_INET,
                &clientAddr.sin_addr,
                ipBuffer,
                sizeof(ipBuffer));

            int clientPort =
                ntohs(
                    clientAddr.sin_port);

            std::string clientIP =
                ipBuffer;

            // =========================
            // BANNED IPS
            // =========================

            if (bannedIPs.find(
                clientIP)
                != bannedIPs.end())
            {
                SendText(
                    clientSocket,
                    "403 Forbidden",
                    "Banned");

                shutdown(
                    clientSocket,
                    SD_BOTH);

                closesocket(
                    clientSocket);

                activeConnections--;

                continue;
            }

            // =========================
            // WHITELIST
            // =========================

            if (config.whitelistEnabled)
            {
                if (!IsWhitelisted(
                    clientIP,
                    whitelist))
                {
                    SendText(
                        clientSocket,
                        "403 Forbidden",
                        "IP not allowed");

                    shutdown(
                        clientSocket,
                        SD_BOTH);

                    closesocket(
                        clientSocket);

                    activeConnections--;

                    continue;
                }
            }

            // =========================
            // RECEIVE REQUEST
            // =========================

            char buffer[4096];

            int bytesReceived =
                recv(
                    clientSocket,
                    buffer,
                    sizeof(buffer) - 1,
                    0);

            if (bytesReceived <= 0)
            {
                shutdown(
                    clientSocket,
                    SD_BOTH);

                closesocket(
                    clientSocket);

                activeConnections--;

                continue;
            }

            buffer[bytesReceived] =
                '\0';

            std::string request =
                buffer;

            // =========================
            // DEFAULT FILE
            // =========================

            std::string fileName =
                "EggbyConfig.properties";

            // =========================
            // PARSE GET
            // =========================

            if (request.find(
                "GET /")
                != std::string::npos)
            {
                size_t start =
                    request.find(
                        "GET /") + 5;

                size_t end =
                    request.find(
                        " HTTP/");

                if (end !=
                    std::string::npos)
                {
                    fileName =
                        request.substr(
                            start,
                            end - start);

                    if (fileName.empty())
                    {
                        fileName =
                            "EggbyConfig.properties";
                    }
                }
            }

            // =========================
            // SANDBOX PATH
            // =========================

            fs::path requestedPath =
                limboFolder /
                fileName;

            fs::path normalized =
                fs::weakly_canonical(
                    requestedPath);

            fs::path sandboxRoot =
                fs::weakly_canonical(
                    limboFolder);

            // =========================
            // ACCESS VIOLATION
            // =========================

            if (normalized.string().find(
                sandboxRoot.string()) != 0)
            {
                SendText(
                    clientSocket,
                    "403 Forbidden",
                    "Access Violation");

                shutdown(
                    clientSocket,
                    SD_BOTH);

                closesocket(
                    clientSocket);

                activeConnections--;

                continue;
            }

            // =========================
            // EXTENSION
            // =========================

            std::string extension =
                normalized
                .extension()
                .string();

            std::transform(
                extension.begin(),
                extension.end(),
                extension.begin(),
                ::tolower);

            // =========================
            // EXECUTABLE BLOCK
            // =========================

            std::vector<std::string>
                executableExtensions =
            {
                ".exe",
                ".dll",
                ".bat"
            };

            bool isExecutable =
                std::find(
                    executableExtensions.begin(),
                    executableExtensions.end(),
                    extension)
                != executableExtensions.end();

            if (isExecutable)
            {
                if (!allowExecutablesAccess)
                {
                    SendText(
                        clientSocket,
                        "403 Forbidden",
                        "Executable access blocked");

                    shutdown(
                        clientSocket,
                        SD_BOTH);

                    closesocket(
                        clientSocket);

                    activeConnections--;

                    continue;
                }

                if (!allowExecutableDownloads)
                {
                    SendText(
                        clientSocket,
                        "403 Forbidden",
                        "Executable downloads blocked");

                    shutdown(
                        clientSocket,
                        SD_BOTH);

                    closesocket(
                        clientSocket);

                    activeConnections--;

                    continue;
                }
            }

            // =========================
            // EXTENSION WHITELIST
            // =========================

            std::vector<std::string>
                allowedExtensions =
            {
				// Audio
                ".mp3",
                ".wav",
                ".ogg",
				".flac",
				".aac",
				".m4a",
				".opus",
                
				// Documents
                ".doc",
                ".docx",
                ".xls",
                ".xlsx",
                ".ppt",
                ".pptx",
                ".pdf",

				// Images
                ".svg",
                ".png",
                ".jpg",
                ".jpeg",
                ".webp",
                ".avif",
                ".tiff",
                ".bmp",
                ".ico",

				// Animated images
                ".gif",

				// Code files
                ".cpp",
                ".h",
                ".py",
                ".java",
                ".cs",
                ".lua",
                ".json",
                ".xml",
                ".yml",
                ".yaml",
                ".js",
                ".html",
                ".css",
                ".properties",

				// Videos
                ".mp4",
                ".avi",
                ".mkv",
                ".webm",
                ".flv",
                ".mov",

                // Texts
                ".log",
                ".md",
                ".txt",

				// Custom extensions
                ".eggby",
                ".rawdata",

                // Archives
                ".zip",
                ".rar",
                ".7z",

				// Executables (if allowed)
                ".exe",
                ".dll",
                ".bat"
            };

            if (std::find(
                allowedExtensions.begin(),
                allowedExtensions.end(),
                extension)
                == allowedExtensions.end())
            {
                SendText(
                    clientSocket,
                    "403 Forbidden",
                    "Blocked extension");

                shutdown(
                    clientSocket,
                    SD_BOTH);

                closesocket(
                    clientSocket);

                activeConnections--;

                continue;
            }

            // =========================
            // HIDDEN FILES
            // =========================

            if (hiddenFiles.find(
                normalized
                .filename()
                .string())
                != hiddenFiles.end())
            {
                SendText(
                    clientSocket,
                    "404 Not Found",
                    "File hidden");

                shutdown(
                    clientSocket,
                    SD_BOTH);

                closesocket(
                    clientSocket);

                activeConnections--;

                continue;
            }

            // =========================
            // LOGGING
            // =========================

            std::cout
                << clientIP
                << ":"
                << clientPort
                << " connected on "
                << GetLocalTime()
                << " and grabbed file "
                << normalized
                .filename()
                .string()
                << "\n";

            // =========================
            // SEND FILE
            // =========================

            SendFile(
                clientSocket,
                normalized);

            // =========================
            // CLEANUP
            // =========================

            shutdown(
                clientSocket,
                SD_BOTH);

            closesocket(
                clientSocket);

            activeConnections--;
        }

        closesocket(
            serverSocket);

        WSACleanup();
    }
    catch (const std::exception& e)
    {
        ShowFatal(
            e.what());

        return 1;
    }
    catch (...)
    {
        ShowFatal(
            "Unknown fatal error.");

        return 1;
    }

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
