#pragma once

#include <unordered_map>
#include <winrt/Windows.Media.Control.h>
#include <jni.h>

using namespace std;
using namespace winrt::Windows::Media;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Storage::Streams;
using namespace Control;

using Repeat = MediaPlaybackAutoRepeatMode;
using Status = GlobalSystemMediaTransportControlsSessionPlaybackStatus;
using Session = GlobalSystemMediaTransportControlsSession;
using SessionManager = GlobalSystemMediaTransportControlsSessionManager;
using StreamReference = IRandomAccessStreamReference;

namespace utility {
    extern jbyteArray g_thumbnail;
    extern unordered_map<string, string> kHashes;
    Session get_session();
    jobject get_status(JNIEnv* env, const Status& status);
    jobject get_repeat(JNIEnv* env, const IReference<Repeat>& repeat);
    jstring get_source(JNIEnv* env, const winrt::hstring& h_str);
    jbyteArray get_thumbnail(JNIEnv* env, const StreamReference& reference);
}