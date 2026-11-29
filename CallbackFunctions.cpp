#include <iostream>
#include <vector>
#include <string>

// 1. Callback signature definition
typedef void (*EventCallback)(int statusCode, void* userData);

// 2. Caller class
class DataDownloader {
private:
    EventCallback m_callback;
    void* m_userData;

public:
    DataDownloader() : m_callback(NULL), m_userData(NULL) {}

    void setCallback(EventCallback cb, void* userData = NULL) {
        m_callback = cb;
        m_userData = userData;

        std::cout << "Callback: " << m_callback << std::endl;
        std::cout << "m_userData: " << *(int*)m_userData << std::endl;
    }

    // void startDownload() // Example for standalone
    // {
    //     std::cout << "[Downloader] Starting task...\n";
    //     int status = 200; // Simulated result

    //     // Example with integers
    //     int intVar[3] = {75, 2, -1}; 
    //     int sentinel = -1;
    //     // m_userData = &intVar;

    //     // Example with string
    //     std::string nameVar = "hello";
    //     m_userData = &nameVar;
        
    //     if (m_callback != NULL) {
    //         m_callback(status, m_userData);
    //     }
    // }

    void startDownload() {
        std::cout << "[Downloader] Starting task...\n";
        int status = 200; // Simulated result
        if (m_callback != NULL) {
            m_callback(status, m_userData);
        }
    }
};

// 3b. Class-based callback
class Application {
private:
    int m_successCount;

public:
  struct CallbackContext {
        // MyHandler* instance;
        int dummyVar;
        // int length;
    };
    Application() : m_successCount(0) {}

    static void callbackBridge(int statusCode, void* userData) 
    {
        std::cout << "Application status: " << statusCode << std::endl;  
        std::cout << "Application userData: " << *(int*)userData << std::endl;
        
        Application* app = static_cast<Application*>(userData);
        if (app != NULL) 
        {
            app->onTaskFinished(statusCode);
        }
    }

    void onTaskFinished(int statusCode) {
        if (statusCode == 200) {
            std::cout << "!!Success Count: " << m_successCount << std::endl;
            m_successCount++;
        }
        std::cout << "[Application] Code: " << statusCode 
                  << " | Success count: " << m_successCount << "\n";
    }
};

int main() {
    DataDownloader downloader;

    // Test 1: Using a standalone function
    // int dummyVar = 450; // A starter variable that was passed in to be overwritten
    // downloader.setCallback(&simpleCallback, &dummyVar);
    // downloader.startDownload();

    std::cout << "----------------------------------------\n";

    // // Test 2: Using a class member function
    // Application myApp;
    Application::CallbackContext ctx;
    int status = 1;
    int dummyVar = 450;
    // int* dummyPtr = &dummyVar;
    ctx.dummyVar = dummyVar;
    downloader.setCallback(&Application::callbackBridge, &ctx);
    // downloader.setCallback(&Application::callbackBridge(status, NULL), &myApp);
    downloader.startDownload();
    // downloader.startDownload();

    return 0;
}

// 3a. Standalone callback
// void simpleCallback(int statusCode, void* userData) {

//   // Example: Array terminated by -1
//   // int* ptr = static_cast<int*>(userData);

//   // for (int* p = ptr; *p != -1; ++p) 
//   // {
//   //   std::cout << *p << " " << std::endl;
//   // }
//   // The print oout below will only print the value at the head of the pointer
//   // std::cout << "[Simple m_userData] Task done! Code: " << *(int*)(userData) << "\n";

//   // Example: String data 
//   std::string* namePtr = static_cast<std::string*>(userData);
//   std::cout << "String Variable: " << *namePtr << std::endl; 
//   // std::cout << "String Variable: " << *(std::string*)(userData) << std::endl; 
  
//   std::cout << "[Simple Callback] Task done! Code: " << statusCode << "\n";
  
// }
