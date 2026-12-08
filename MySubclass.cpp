/**************************
 * File: MySubclass.cpp
 *************************/

#include "MyLog.h"
static MyLog& myLog = MyLog::getSingleton();  // get the singleton instance...


#include "MySubclass.h"


/******************************/


MySubclass::MySubclass()
{
}


MySubclass::~MySubclass()
{
}



/**
 * write some messages to all log-levels...
 */
void MySubclass::displayMessages()
{
 myLog.doDebug("MySubclass::displayMessages()");

  myLog.doDebug("MySubclass::displayMessages(): this is a debug message...");
  myLog.doOutput("MySubclass::displayMessages(): this is an output message...");
  myLog.doError("MySubclass::displayMessages(): this is an error message...");
  myLog.doWarning("MySubclass::displayMessages(): this is a warning message...");
}

