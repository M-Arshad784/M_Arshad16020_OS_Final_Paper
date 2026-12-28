#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
using namespace std;

int main()
{
    string name, reg;

    cout << "Enter name: ";
    getline(cin, name);

    cout << "Enter registration number: ";
    getline(cin, reg);

    int fd = open("students.txt", O_WRONLY | O_CREAT | O_APPEND, 0666);

    if (fd == -1)
    {
        cout << "Error opening file";
        return 1;
    }

    string record = name + "\n" + reg + "\n";

    if (write(fd, record.c_str(), record.size()) == -1)
    {
        cout << "Error writing file";
        close(fd);
        return 1;
    }

    close(fd);

    fd = open("students.txt", O_RDONLY);

    if (fd == -1)
    {
        cout << "Error reading file";
        return 1;
    }

    char buffer[100];
    ssize_t n;
    int total = 0;

    cout << "\nStudent Records:\n";

    while ((n = read(fd, buffer, sizeof(buffer))) > 0)
    {
        cout.write(buffer, n);
        total += n;
    }

    if (n == -1)
    {
        cout << "Error reading file";
        close(fd);
        return 1;
    }

    cout << "\nTotal bytes read: " << total << endl;

    close(fd);

    return 0;
}