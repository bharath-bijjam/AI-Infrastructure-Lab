
#include <iostream>
#include <thread>

void downloadFile()
{
    std::cout << "Downloading file...\n";
}

void processFile()
{
    std::cout << "Processing file...\n";
}

int main()
{
    std::thread t1(processFile);
    std::thread t2(downloadFile);

   t1.join();
   t2.join();

    std::cout << "Main completed\n";

    return 0;
}
