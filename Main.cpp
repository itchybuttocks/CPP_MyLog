/*****************************************
# File:    Main.cpp
# Purpose: shows message logging using "MyLog"
********************************************/

#include "MyLog.h"
static MyLog& myLog = MyLog::getSingleton();  // get the singleton instance...


#include "MySubclass.h"  // just for illustration...
MySubclass mySubclass;


/********************************/


int main(int argc, char* argv[])
{
  myLog.enableFile(true);            // enable message writings to file...
  myLog.setFilename("./MyLog.log");  // set the name and path of the log-file...
  myLog.setMaxFileSize(0xfff);       // set the maximum size of the log-file...

  myLog.enableConsole(true);         // enable message writings to console...

  // enabling log-levels...
  myLog.enableDebug(true);
  myLog.enableOutput(true);
  myLog.enableError(true);
  myLog.enableWarning(true);

  // write some messages to all log-levels...
  myLog.doDebug("Main::main()");

  myLog.doDebug("Main::main(): this is a debug message...");
  myLog.doOutput("Main::main(): this is an output message...");
  myLog.doError("Main::main(): this is an error message...");
  myLog.doWarning("Main::main(): this is a warning message...");

  // shows message logging within a subclass...
  mySubclass.displayMessages();

  return 0;
}



