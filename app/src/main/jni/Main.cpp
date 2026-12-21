#include <list>
#include <vector>
#include <cstring>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <string>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.hpp"
#include "Menu/Menu.hpp"
#include "Menu/Jni.hpp"
#include "Includes/Macros.h"
#define targetLibName OBFUSCATE("libil2cpp.so")

struct MemPatches {
    MemoryPatch freeBuy[13];
} gPatches;

void Changes(JNIEnv *env, jclass clazz, jobject obj, jint featNum, jstring featName, jint value, jlong Lvalue, jboolean boolean, jstring text) {
    if (featNum == 0) {
        for (int i = 0; i < 13; i++) {
            if (boolean) gPatches.freeBuy[i].Modify();
            else gPatches.freeBuy[i].Restore();
        }
    }
}

jobjectArray GetFeatureList(JNIEnv *env, jobject context) {
    const char *features[] = {
        OBFUSCATE("Category_Subway v3.73.1"),
        OBFUSCATE("0_Toggle_Free Shopping / Unlock All")
    };
    jobjectArray ret = env->NewObjectArray(2, env->FindClass(OBFUSCATE("java/lang/String")), env->NewStringUTF(""));
    for (int i = 0; i < 2; i++) {
        env->SetObjectArrayElement(ret, i, env->NewStringUTF(features[i]));
    }
    return ret;
}

void *hack_thread(void *) {
    while (!isLibraryLoaded(targetLibName)) {
        sleep(1);
    }
#if defined(__aarch64__)
    const char* r[13] = {
        "0x3DF5A40", "0x3DF5A7C", "0x3DFA32C", "0x3DFA368", "0x250F8DC",
        "0x2447DB4", "0x2447EB4", "0x244803C", "0x244813C", "0x2447F8C",
        "0x2447FE4", "0x2448310", "0x24483B0"
    };
    for (int i = 0; i < 13; i++) {
        gPatches.freeBuy[i] = MemoryPatch::createWithHex("libil2cpp.so", str2Offset(r[i]), "20 00 80 D2 C0 03 5F D6");
    }
#endif
    return NULL;
}
__attribute__((constructor))
void lib_main() {
    // Create a new thread so it does not block the main thread, means the game would not freeze
    pthread_t ptid;
    pthread_create(&ptid, NULL, hack_thread, NULL);
}