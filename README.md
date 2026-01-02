# CCrawl

One of my first independent projects, the idea was making a Web Crawler in C. I was inspired by a lab exercise from the Web Applications course I had in College, where we made a small web crawler, but in Python, using the sockets module, rather than C. The crawler's functionality was quite limited because it used regular sockets, without SSL/TLS, so it could not make requests to any websites using HTTPS. Instead of using sockets for this project, I decided to use libcurl, an open source library that abstracts away the concept of sockets with the goal of achieving better functionality. I made it in the form of a CLI command, supporting the configuration of several different parameters.

## Build instructions

On Windows, the project can be built either manually with MSBuild or by opening the solution file (.sln) in Visual Studio and pressing build. Neither of these come pre-installed on Windows, so they must be installed manually. Both Visual Studio and MSBuild can be installed from Microsoft's official page https://visualstudio.microsoft.com/downloads/. MSBuild is included in the Visual Studio build tools under tools for visual studio. For Unix-based systems, I have included a makefile for building a project. Note that the project is dependent on libcurl.

### Windows

First either download the pre-built binaries for libcurl from https://curl.se/windows/ or install libcurl using vcpkg. Open the solution file (.sln) in Visual Studio, right click on the solution and click build solution, or use the shortcut `CTRL + Shift + B`. If you're using MSBuild, either add the MSBuild executable folder to PATH, or Paste the path to the executable into a PowerShell like so: `<path-to-your-MSBuild-executable> <path-to-the-project-folder> /m /p:configuration=Release`. This will create an executable file in ...\x64\Release that can be launched in PowerShell, this is the desired end-result.

### Unix-based systems (Linux, Mac OS, ...)

To download the library, use the command `sudo apt install libcurl4-openssl-dev`, then, to build the project, run the command `make all`.

## Instructions for use

Either add the folder with the executable to PATH or navigate to the folder containing it (in CLI) and type `./ccrawl <parameters>`. The syntax for usage of the command is ./ccrawl <URL> <search-breadth> <additional-parameters>. Additional parameters include minimum allowed bandwidth, a timeout limit, a work mode and a timeout limit for maximum time allowed at minimum bandwidth. For example, incorporating all those would look like `./ccrawl https://www.google.com/ 10 --work-mode=strict --set-timeout=10000 --set-min-bandwidth=5 --set-min-bandwidth-time=5`. This would start crawling from google.com, visit up to 10 URLs, with a timeout of 10000 ms (10 s) for each, a minimum bandwidth limit of 5 B/s with a timeout limit of 5 seconds at 5 B/s bandwidth, as well as using "strict mode". Strict mode omits URLs containing the same root domain at the cost of the total number of URLs in the end. The default work mode is normal.