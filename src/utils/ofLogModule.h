#pragma once

#include <ofLog.h>

#define LOG_VERBOSE ofLogVerbose(MODULE)
#define LOG_NOTICE  ofLogNotice(MODULE)
#define LOG_WARNING ofLogWarning(MODULE)
#define LOG_ERROR   ofLogError(MODULE)
#define LOG_FATAL   ofLogFatalError(MODULE)

class ofLogModule {
    public:
        ofLogModule(const std::string& module) : MODULE(module){}
        const std::string MODULE;
};