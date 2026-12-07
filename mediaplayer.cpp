#include "mediaplayer.h"

#include <winrt/Windows.Foundation.h>

#include "utility.h"

JNIEXPORT jobject JNICALL Java_cicadas_mixtape_mediaplayer_MediaPlayer_getSession(JNIEnv* env, jobject obj) {
    const auto session = utility::get_session();

    if (!session) {
        return nullptr;
    }

    const auto media_properties = session.TryGetMediaPropertiesAsync().get();

    if (!media_properties) {
        return nullptr;
    }

    const auto timeline_properties = session.GetTimelineProperties();

    if (!timeline_properties) {
        return nullptr;
    }

    const auto playback_info = session.GetPlaybackInfo();

    if (!playback_info) {
        return nullptr;
    }

    jclass clazz = env->FindClass("cicadas/mixtape/mediaplayer/MediaSession");
    jmethodID method = env->GetMethodID(clazz, "<init>", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;[BLcicadas/mixtape/mediaplayer/MediaStatus;Lcicadas/mixtape/mediaplayer/MediaRepeat;JJZ)V");

    jstring author = env->NewStringUTF(winrt::to_string(media_properties.Artist()).c_str());
    jstring track = env->NewStringUTF(winrt::to_string(media_properties.Title()).c_str());
    jstring source = utility::get_source(env, session.SourceAppUserModelId());
    jbyteArray thumbnail = utility::get_thumbnail(env, media_properties.Thumbnail());
    jobject status = utility::get_status(env, playback_info.PlaybackStatus());
    jobject repeat = utility::get_repeat(env, playback_info.AutoRepeatMode());
    jlong end_time = duration_cast<chrono::milliseconds>(timeline_properties.EndTime()).count();
    jlong current_time = duration_cast<chrono::milliseconds>((playback_info.PlaybackStatus() == Status::Playing ? winrt::clock::now() - timeline_properties.LastUpdatedTime() : chrono::seconds(0)) + timeline_properties.Position()).count();
    jboolean shuffle = playback_info.IsShuffleActive() && playback_info.IsShuffleActive().Value() ? JNI_TRUE : JNI_FALSE;
    jobject new_object = env->NewObject(clazz, method, author, track, source, thumbnail, status, repeat, end_time, current_time, shuffle);

    env->DeleteLocalRef(clazz);
    env->DeleteLocalRef(author);
    env->DeleteLocalRef(track);
    env->DeleteLocalRef(source);
    env->DeleteLocalRef(status);
    env->DeleteLocalRef(repeat);

    return new_object;
}