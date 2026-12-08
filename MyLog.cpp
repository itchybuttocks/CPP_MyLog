/**************************
 * File: MyLog.cpp
 *************************/


#include "MyLog.h"

//#define MYDEBUG
#undef MYDEBUG

/********************************/


MyLog::MyLog()
{
}



MyLog& MyLog::getSingleton()
{
  static MyLog instance;
  return instance; // return a static reference of this instance...
}


void MyLog::setFilename(string name)
{
  strFileName = name;
}


/***************************/


void MyLog::doDebug(string message)
{
  if(statusDebug == true)
  {
    message = getCurrentTime() + ",D:" + message;

    if(statusConsole == true)
    {
      std::cout << message << std::endl;
    }

    if(statusFile == true)
    {
      limitFilesize(strFileName);

      std::ofstream file(strFileName, std::ios::app);  // append message to file...

      if (!file)
      {
        return; // error, could not open the file...
      }

      file << message << '\n';
      file.close();
    }
  }
}



void MyLog::doOutput(string message)
{
  if(statusOutput==true)
  {
    message = getCurrentTime() + ",O:" + message;

    if(statusConsole == true)
    {
      std::cout << message << std::endl;
    }

    if(statusFile == true)
    {
      limitFilesize(strFileName);

      std::ofstream file(strFileName, std::ios::app);  // append message to file...

      if (!file)
      {
        return; // error, could not open the file...
      }

      file << message << std::endl;
      file.close();
    }
  }
}



/**
 * the same as doOutput() but without using "std::endl"...
 */
void MyLog::doPrint(string message)
{
  if(statusOutput == true)
  {
    message = getCurrentTime() + ",O:" + message;

    if(statusConsole == true)
    {
      std::cout << message;
    }

    if(statusFile==true)
    {
      limitFilesize(strFileName);

      std::ofstream file(strFileName, std::ios::app);  // append message to file...

      if (!file)
      {
        return; // error, could not open the file...
      }

      file << message;
      file.close();
    }
  }
}




void MyLog::doError(string message)
{
  if(statusError == true)
  {
    message = getCurrentTime() + ",E:" + message;

    if(statusConsole == true)
    {
      std::cout << message << std::endl;
    }

    if(statusFile == true)
    {
      limitFilesize(strFileName);

      std::ofstream file(strFileName, std::ios::app);  // append message to file...

      if (!file)
      {
        return; // error, could not open the file...
      }

      file << message << '\n';
      file.close();
    }
  }
}



void MyLog::doWarning(string message)
{
  if(statusWarning == true)
  {
    message = getCurrentTime() + ",W:" + message;

    if(statusConsole == true)
    {
      std::cout << message << std::endl;
    }

    if(statusFile == true)
    {
      limitFilesize(strFileName);

      std::ofstream file(strFileName, std::ios::app);  // append message to file...

      if (!file)
      {
        return; // error, could not open the file...
      }

      file << message << '\n';
      file.close();
    }
  }
}

/**************************************/


void MyLog::enableConsole(bool status)
{
  statusConsole = status;
}


void MyLog::enableFile(bool status)
{
  statusFile = status;
}


void MyLog::enableDebug(bool status)
{
  statusDebug = status;
}



void MyLog::enableOutput(bool status)
{
  statusOutput = status;
}



void MyLog::enableError(bool status)
{
  statusError = status;
}



void MyLog::enableWarning(bool status)
{
  statusWarning = status;
}



/**
* returns the current time as formatted string...
* example: "2025-11-07|21:52:09"
*/
string MyLog::getCurrentTime()
{
#ifdef MYDEBUG
  cout << "getCurrentTime()" << endl;
#endif

  time_t now = chrono::system_clock::to_time_t(chrono::system_clock::now());
  struct tm* datetime;
  char charBuffer[40];

  datetime = localtime(&now);
  strftime(charBuffer, sizeof(charBuffer), "%Y-%m-%d|%H:%M:%S", datetime);

  return string(charBuffer);
}



/********************************************************/


/**
 * checks the file-extension and size of the given file.
 * if the file exceeds MAX_FILESIZE,
 * an existing backup-file will be removed from disk space
 * and the master-filename will be renamed to the backup-filename.
 * return true if the size of the master-file has been cut off.
 */
bool MyLog::limitFilesize(string filename)
{
#ifdef MYDEBUG
  cout << "MyLog::limitFilesize(" << filename << ")" << endl;
#endif

  string strMasterFile = filename;

  if(fileExists(strMasterFile) == false)
  {
    // cerr << "warning, file " << strMasterFile << " does not exists..." << endl;
    return false;
  }

  filesystem::path p(strMasterFile);  // manipulate the file path...
  string strExtension = p.extension();

  if(strExtension != FILE_EXTENSION)
  {
    cerr << "error, unsupported file-extension " << strExtension << endl;
    return false;
  }

  bool limit = false;
  uintmax_t uiFilesize = getFilesize(strMasterFile);

#ifdef MYDEBUG
  cout << "file size: " << uiFilesize << " bytes" << endl;
#endif

  string strBackupFile = strMasterFile + FILE_EXTENSION_ADDON;  // derive the backup-filename from master-filename...

  if(uiFilesize > uiMaxFileSize)
  {
    // check if backup-filename exists...
    if (filesystem::exists(strBackupFile) == true)
    {
      removeFile(strBackupFile);  // removing the backup file...
    }

    // rename master-filename to backup-filename...
    if(renameFile(strMasterFile, strBackupFile) == true)
    {
      // removing the master file.
      // if it fails because it is still open, the next call will do the job...
      removeFile(strMasterFile);
    }

    limit = true;
  }

  return limit;
}



/**
 * renames a file...
 */
bool MyLog::renameFile(string master, string backup)
{
#ifdef MYDEBUG
  cout << "MyLog::renameFile(" << master << "," << backup << ")" << endl;
#endif

  if (rename(master.c_str(), backup.c_str()) != 0)
  {
    cerr << "error renaming file..." << endl;
    return false;
  }

#ifdef MYDEBUG
  cout << "file renamed successfully..." << endl;
#endif

  return true;
}


/**
 * removes a file...
 */
bool MyLog::removeFile(string filename)
{
#ifdef MYDEBUG
  cout << "MyLog::removeFile(" << filename << ")" << endl;
#endif

  if(fileExists(filename) == false)
  {
    // nothing needs to be deleted, because the file does not exist..."
    return false;
  }

  int status = remove(filename.c_str());

  if (status != 0 )
  {
    cerr << "error, removing file " << filename << " failed..." << endl;
    return false;
  }
#ifdef MYDEBUG
  else
  {
    cout << "file successfully deleted..." << endl;
  }
#endif

  return true;
}



/**
 * gets the size of the file...
 */
uintmax_t MyLog::getFilesize(string filename)
{
#ifdef MYDEBUG
  cout << "MyLog::getFilesize(" << filename << ")" << endl;
#endif

  uintmax_t fileSize = 0;

  try
  {
    fileSize = filesystem::file_size(filename.c_str());
  }
  catch (const filesystem::filesystem_error& e)
  {
    cerr << "error: " << e.what() << endl;
  }

  return fileSize;
}



/**
 * checks if file exists...
 */
bool MyLog::fileExists(string filename)
{
  return filesystem::exists(filename);
}



/**
 * sets the max files size in bytes...
 */
bool MyLog::setMaxFileSize(uintmax_t size)
{
  bool bStatus = false;

  if(size < FILESIZE_MIN)
  {
    uiMaxFileSize = FILESIZE_MIN;
  }
  else if(size > FILESIZE_MAX)
  {
    uiMaxFileSize = FILESIZE_MAX;
  }
  else
  {
    uiMaxFileSize = size;
    bStatus = true;
  }

  return bStatus;
}


