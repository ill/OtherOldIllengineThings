//
//  iOsFile.h
//  Make It Rain
//
//  Created by fireswing studios on 3/16/13.
//  Copyright (c) 2013 Fireswing Studios. All rights reserved.
//

#ifndef ILL_IOS_FILE_H_
#define ILL_IOS_FILE_H_

#include <string>

namespace illIOs {

/**
 Use ios to get a raw path for a resource.
 This is what you need to use as the file name when opening files for reading
 with the FileSystem.
 
 @param fileName The file name.
 @param extension The file extension.
 */
const std::string getPathForResource(const char * fileName, const char * extension);
}

#endif
