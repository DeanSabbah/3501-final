#pragma once

#define LOG_VERBOSE ofLogVerbose(logModule())
#define LOG_NOTICE  ofLogNotice(logModule())
#define LOG_WARNING ofLogWarning(logModule())
#define LOG_ERROR   ofLogError(logModule())
#define LOG_FATAL   ofLogFatalError(logModule())

#define LOG_MODULE(name) \
    virtual const char* logModule() const { return name; }

#define LOG_MODULE_OVERRIDE(name) \
    const char* logModule() const override { return name; }

inline const char* logModule() { return ""; }