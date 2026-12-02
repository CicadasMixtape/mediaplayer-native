#include "mediasession.h"
#include "utility.h"

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_play(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TryPlayAsync();
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_next(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TrySkipNextAsync();
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_previous(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TrySkipPreviousAsync();
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_stop(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TryStopAsync();
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_pause(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TryPauseAsync();
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeRepeat(JNIEnv* env, jobject obj, jobject repeat) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    jclass clazz = env->GetObjectClass(repeat);
    jmethodID method = env->GetMethodID(clazz, "name", "()Ljava/lang/String;");

    Repeat new_repeat;
    const auto j_string = reinterpret_cast<jstring>(env->CallObjectMethod(repeat, method));
    const char* chars = env->GetStringUTFChars(j_string, nullptr);
    std::string string(chars);

    env->DeleteLocalRef(clazz);
    env->ReleaseStringUTFChars(j_string, chars);

    if (string == "LIST") {
        new_repeat = Repeat::List;
    } else if (string == "TRACK") {
        new_repeat = Repeat::Track;
    } else {
        new_repeat = Repeat::None;
    }

    session.TryChangeAutoRepeatModeAsync(new_repeat);
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeShuffle(JNIEnv* env, jobject obj, jboolean shuffle) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TryChangeShuffleActiveAsync(shuffle);
}

JNIEXPORT void JNICALL Java_cicadas_mixtape_mediaplayer_MediaSession_changeTime(JNIEnv* env, jobject obj, jlong seconds) {
    const auto session = utility::get_session();

    if (!session) {
        return;
    }

    session.TryChangePlaybackPositionAsync(chrono::duration_cast<TimeSpan>(chrono::seconds(seconds)).count());
}