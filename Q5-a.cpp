#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main()
{
    int fd[2];

    if (pipe(fd) == -1)
    {
        cout << "Pipe failed";
        return 1;
    }

    int p = fork();

    if (p == -1)
    {
        cout << "Fork failed";
        return 1;
    }

    if (p == 0) // Child
    {
        close(fd[1]);

        char buffer[100];

        read(fd[0], buffer, sizeof(buffer));

        cout << "Child received: " << buffer << endl;

        close(fd[0]);
    }
    else // Parent
    {
        close(fd[0]);

        string msg = "Hello Child";

        write(fd[1], msg.c_str(), msg.size() + 1);

        cout << "Parent sent: " << msg << endl;

        close(fd[1]);

        wait(NULL);
    }

    return 0;
}