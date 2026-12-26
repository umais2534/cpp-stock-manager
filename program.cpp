#include "MainForm.h" // Replace with your form's header file

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
void Main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Replace 'StockTradingSystem' with your namespace
    StockTradingSystem::MainForm form; 
    Application::Run(%form);
}