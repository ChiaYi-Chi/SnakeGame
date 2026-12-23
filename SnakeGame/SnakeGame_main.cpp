/**
 * @file SnakeGame_main.cpp
 * @brief Program entry point (the CppCLR_WinformsProject template has a similar file)
 *
 * If your project template already has main(), do not add this file;
 * just make sure the namespace in Application::Run matches Form1.h.
 */
#include "pch.h"
#include "Form1.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew CppCLRWinFormsProject::Form1());
    return 0;
}
