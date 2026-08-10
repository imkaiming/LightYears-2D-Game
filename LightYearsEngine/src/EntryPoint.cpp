#include "EntryPoint.h"

int main()
{
    ly::Application* myApp = GetApplication();
    myApp->run();
    delete myApp;
}