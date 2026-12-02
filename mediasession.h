#pragma once

#include <jni.h>

extern "C" {
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_play(JNIEnv* env, jobject obj);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_next(JNIEnv* env, jobject obj);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_previous(JNIEnv* env, jobject obj);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_stop(JNIEnv* env, jobject obj);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_pause(JNIEnv* env, jobject obj);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeRepeat(JNIEnv* env, jobject obj, jobject repeat);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeShuffle(JNIEnv* env, jobject obj, jboolean shuffle);
JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeTime(JNIEnv* env, jobject obj, jlong seconds);
}