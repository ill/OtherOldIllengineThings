//
//  iOsFile.mm
//  Make It Rain
//
//  Created by fireswing studios on 3/16/13.
//  Copyright (c) 2013 Fireswing Studios. All rights reserved.
//

#include "iOsFile.h"
#include "Logging/logging.h"

namespace illIOs {

const std::string getPathForResource(const char * fileName, const char * extension) {
    NSString * pathName = [[NSBundle mainBundle] pathForResource:[NSString stringWithCString:fileName
                                                                                    encoding:NSASCIIStringEncoding]
                           
                                                          ofType:[NSString stringWithCString:extension
                                                                                    encoding:NSASCIIStringEncoding] ];
    
    if(pathName == nil) {
        LOG_FATAL_ERROR("File %s.%s not found in bundle", fileName, extension);
    }
    
    return std::string([pathName cStringUsingEncoding:NSASCIIStringEncoding]);
}

}