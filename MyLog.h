/**************************
 * File: MyLog.h
 *************************/

#ifndef MYLOG_H
#define MYLOG_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdint>


#define FILESIZE_MIN  0xf         // minimum file size in bytes...
#define FILESIZE_DEFAULT  0xfff   // default file size in bytes...
#define FILESIZE_MAX  0xffff      // maximum file size in bytes...
#define FILE_EXTENSION ".log"     // the used file-extension to be used as filter...
#define FILE_EXTENSION_ADDON "2"  // the addon file-extention fro the backup-file...


using namespace std;


/********************************/


class MyLog
{
public:
  static MyLog& getSingleton();
  void setFilename(string name);
  void doDebug(string message);
  void doOutput(string message);
  void doPrint(string message);
  void doError(string message);
  void doWarning(string message);
  void enableConsole(bool status);
  void enableFile(bool status);
  void enableDebug(bool status);
  void enableOutput(bool status);
  void enableError(bool status);
  void enableWarning(bool status);
  bool setMaxFileSize(uintmax_t size);
  /*****/
  bool renameFile(string master, string backup);
  bool removeFile(string name);
  uintmax_t getFilesize(string name);
  bool limitFilesize(string master);
  bool fileExists(string filename);

private:
  MyLog();
  MyLog(const MyLog&) = delete; // preventing copying
  MyLog& operator=(const MyLog&) = delete; // preventing assignment
  /*****/
  string strFileName = "MyLog.log";  // default name of log-file...
  bool statusFile = false;
  bool statusConsole = false;
  bool statusDebug = false;
  bool statusOutput = false;
  bool statusError = false;
  bool statusWarning = false;
  string getCurrentTime();
  uintmax_t uiMaxFileSize = FILESIZE_DEFAULT;  // initializes default file size in bytes...
};

#endif /* MYLOG_H */
