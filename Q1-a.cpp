#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
using namespace std;

int main()
{
    int choice;

    cout << "1. ls -l" << endl;
    cout << "2. date" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice" << endl;
        return 1;
    }

    int p = fork();

    if (p == -1)
    {
        cout << "Fork failed" << endl;
        return 1;
    }
    else if (p == 0)
    {
        if (choice == 1)
            execlp("ls", "ls", "-l", (char*)nullptr);
        else
            execlp("date", "date", (char*)nullptr);

        perror("exec failed");
        exit(1);
    }
    else
    {
        int status;
        wait(&status);

        if (WIFEXITED(status))
            cout << "Child exit status: "
                 << WEXITSTATUS(status) << endl;
    }

    return 0;
}