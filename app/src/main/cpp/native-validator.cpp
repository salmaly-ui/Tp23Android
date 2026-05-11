#include <jni.h>
#include <string>
#include <fstream>
#include <algorithm>
#include <android/log.h>
#include <unistd.h>
#include <sys/ptrace.h>
#include <dirent.h>
#include <sys/stat.h>
#include <cstring>

#define LOG_TAG "NATIVE_CHECK"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static bool detectTracer() {
    std::ifstream statusFile("/proc/self/status");
    if (!statusFile.is_open()) {
        return false;
    }

    std::string line;
    bool tracerFound = false;

    while (std::getline(statusFile, line)) {
        if (line.find("TracerPid:") != std::string::npos) {
            int pid = 0;
            sscanf(line.c_str(), "TracerPid: %d", &pid);
            if (pid > 0) {
                LOGW("Tracing detected with PID: %d", pid);
                tracerFound = true;
            }
        }
    }

    statusFile.close();
    return tracerFound;
}

static bool scanForMaliciousLibraries() {
    std::ifstream mapsFile("/proc/self/maps");
    if (!mapsFile.is_open()) {
        return false;
    }

    const char* blacklist[] = {"frida", "gdb", "xposed", "magisk", "substrate"};
    std::string currentLine;

    while (std::getline(mapsFile, currentLine)) {
        for (const char* pattern : blacklist) {
            std::string lowerLine = currentLine;
            std::transform(lowerLine.begin(), lowerLine.end(), lowerLine.begin(), ::tolower);

            if (lowerLine.find(pattern) != std::string::npos) {
                LOGW("Suspicious library found: %s", pattern);
                mapsFile.close();
                return true;
            }
        }
    }

    mapsFile.close();
    return false;
}

static bool checkPtrace() {
    long result = ptrace(PTRACE_TRACEME, 0, 0, 0);
    if (result == -1) {
        LOGW("Ptrace indicates debugging");
        return true;
    }
    return false;
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_securitydemo_SecurityValidator_checkSecurityStatus(
        JNIEnv* env,
        jobject /* this */) {

    bool threatDetected = false;

    if (detectTracer()) {
        LOGE("Tracer detected");
        threatDetected = true;
    }

    if (scanForMaliciousLibraries()) {
        LOGE("Malicious library detected");
        threatDetected = true;
    }

    if (checkPtrace()) {
        LOGE("Debug context detected");
        threatDetected = true;
    }

    if (threatDetected) {
        LOGD("Security alert: threats found");
        return JNI_TRUE;
    }

    LOGD("Security check passed");
    return JNI_FALSE;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_securitydemo_SecurityValidator_getNativeMessage(
        JNIEnv* env,
        jobject /* this */) {
    return env->NewStringUTF("Message from native layer - System OK");
}

extern "C"
JNIEXPORT jint JNICALL
Java_com_example_securitydemo_SecurityValidator_computeValue(
        JNIEnv* env,
        jobject /* this */,
        jint input) {

    if (input < 0) {
        return -1;
    }

    int result = 1;
    for (int i = 1; i <= input; i++) {
        result *= i;
        if (result > 1000000) {
            result = 999999;
            break;
        }
    }

    return result;
}