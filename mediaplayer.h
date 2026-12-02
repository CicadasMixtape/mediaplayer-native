#pragma once

#include <jni.h>

extern "C" {
JNIEXPORT jobject JNICALL Java_cicadas_mixtape_mediaplayer_MediaPlayer_getSession(JNIEnv* env, jobject obj);
}