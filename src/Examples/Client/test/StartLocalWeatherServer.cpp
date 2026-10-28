#include <gtest/gtest.h>
#include "NisseMCP/Client.h"
#include "NisseMCP/NisseMCP.h"
#include "NisseMCP/JsonDiscovery.h"

#include <sys/_types/_pid_t.h>
#include<unistd.h>
#include<sys/wait.h>
// #include<sys/prctl.h>
#include<signal.h>
#include<stdlib.h>
#include<string.h>
#include<stdio.h>



using namespace ThorsAnvil::Nisse::MCP;

class Proc
{
    pid_t   pid;
    int     in;
    int     out;
    public:
        Proc(char const* executable);
        ~Proc();

        std::size_t readln(char* buffer, std::size_t size);
        std::size_t writeln(char* buffer, std::size_t size);
};


Proc::Proc(char const* executable)
{
    int inpipefd[2];
    if (pipe(inpipefd) != 0) {
        throw std::runtime_error("Failed to create input pipe");
    }
    int outpipefd[2];
    if (pipe(outpipefd) != 0) {
        close(inpipefd[1]);
        close(inpipefd[0]);
        throw std::runtime_error("Failed to create output pipe");
    }

    pid = fork();
    if (pid == -1) {
        close(outpipefd[0]);
        close(outpipefd[1]);
        close(inpipefd[1]);
        close(inpipefd[0]);
        throw std::runtime_error("Failed to fork");
    }
    if (pid != 0)
    {
        in = inpipefd[0];
        out = outpipefd[1];
        return;
    }

    // Child
    dup2(outpipefd[0], STDIN_FILENO);
    dup2(inpipefd[1], STDOUT_FILENO);
    //dup2(inpipefd[1], STDERR_FILENO);

    //ask kernel to deliver SIGTERM in case the parent dies
    // prctl(PR_SET_PDEATHSIG, SIGTERM);

    //close unused pipe ends
    close(outpipefd[1]);
    close(inpipefd[0]);

    //replace tee with your process
    execl(executable, (char*) NULL);

    // Nothing below this line should be executed by child process. If so, 
    // it means that the execl function wasn't successfull, so lets exit:
    close(outpipefd[0]);
    close(inpipefd[1]);
    exit(1);
}
Proc::~Proc()
{
    close(out);
    close(in);

    kill(pid, SIGKILL); //send SIGKILL signal to the child process

    int status;
    waitpid(pid, &status, 0);
}

std::size_t Proc::readln(char* buffer, std::size_t size)
{
    std::size_t readen = 0;

    while(readen != size) {
        std::size_t count = ::read(in, buffer + readen, size - readen);
        if (count == -1) {
            throw std::runtime_error("Failed to read inputput");
        }
        if (count == 0) {
            break;
        }
        readen += count;
        if (buffer[readen - 1] == '\n') {
            break;
        }
    }
    return readen;
}

std::size_t Proc::writeln(char* buffer, std::size_t size)
{
    std::size_t written = 0;

    while (written != size) {
        std::size_t count = ::write(out, buffer + written, size - written);
        if (count == -1) {
            throw std::runtime_error("Failed to write to output");
        }
        if (count == 0) {
            break;
        }
        written += count;
    }
    std::size_t x = ::write(out, "\n", 1);
    //if (fsync(out) != 0) {
        //throw std::runtime_error("Failed to flush write");
    //}
    return written;
}


TEST(StartLocalWeatherServer, WeatherAppDiscover)
{
    Proc proc("../../../build/bin/Weather");
    char message[] = R"json({"jsonrpc":"2.0","id":"discover","method":"server/discover","params":{"_meta":{"io.modelcontextprotocol/protocolVersion":"2026-07-28","io.modelcontextprotocol/clientInfo":{"name":"ExampleClient","version":"1.0.0"},"io.modelcontextprotocol/clientCapabilities":{}}}})json";
    std::size_t w = proc.writeln(message, sizeof(message));
    ASSERT_EQ(w, sizeof(message));

    char buffer[2000];
    std::size_t r = proc.readln(buffer, 2000);
    std::string_view result{buffer, buffer + r};

    std::size_t      findInstructions   = result.find(R"("instructions":"This server provides weather and resource utilities.")");
    std::size_t      findTTL            = result.find(R"("ttlMs":3600000)");
    std::size_t      findCacheScope     = result.find(R"("cacheScope":"public")");
    ASSERT_NE(std::string_view::npos, findInstructions);
    ASSERT_NE(std::string_view::npos, findTTL);
    ASSERT_NE(std::string_view::npos, findCacheScope);
}
