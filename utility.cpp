#include "utility.h"

#include <iostream>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>

namespace utility {
    jbyteArray g_thumbnail;
    unordered_map<string, string> kHashes = {{"CA9422711AE1A81C", "Firefox"}};

    Session get_session() {
        const SessionManager manager = SessionManager::RequestAsync().get();

        if (!manager) {
            return nullptr;
        }

        Session session = manager.GetCurrentSession();

        if (!session) {
            return nullptr;
        }

        return session;
    }

    jobject get_status(JNIEnv* env, const Status& status) {
        std::string str;

        switch (status) {
            case Status::Closed:
                str = "CLOSED";
                break;
            case Status::Opened:
                str = "OPENED";
                break;
            case Status::Changing:
                str = "CHANGING";
                break;
            case Status::Stopped:
                str = "STOPPED";
                break;
            case Status::Playing:
                str = "PLAYING";
                break;
            case Status::Paused:
                str = "PAUSED";
                break;
        }

        jclass clazz = env->FindClass("cicadas/mixtape/mediaplayer/MediaStatus");
        jfieldID field = env->GetStaticFieldID(clazz, str.c_str(), "Lcicadas/mixtape/mediaplayer/MediaStatus;");
        jobject new_object = env->GetStaticObjectField(clazz, field);

        env->DeleteLocalRef(clazz);

        return new_object;
    }

    jobject get_repeat(JNIEnv *env, const IReference<Repeat>& repeat) {
        std::string str;

        if (repeat) {
            switch (repeat.Value()) {
                case Repeat::None:
                    str = "NONE";
                    break;
                case Repeat::Track:
                    str = "TRACK";
                    break;
                case Repeat::List:
                    str = "LIST";
                    break;
            }
        } else {
            str = "UNSUPPORTED";
        }

        jclass clazz = env->FindClass("cicadas/mixtape/mediaplayer/MediaRepeat");
        jfieldID field = env->GetStaticFieldID(clazz, str.c_str(), "Lcicadas/mixtape/mediaplayer/MediaRepeat;");
        jobject new_object = env->GetStaticObjectField(clazz, field);

        env->DeleteLocalRef(clazz);

        return new_object;
    }

    jstring get_source(JNIEnv* env, const winrt::hstring& h_str) {
        string str = winrt::to_string(h_str);

        if (const auto it = kHashes.find(str); it != kHashes.end()) {
            str = it->second;
        }

        return env->NewStringUTF(str.c_str());
    }

    jbyteArray get_thumbnail(JNIEnv* env, const StreamReference& reference) {
        if (!reference) {
            return env->NewByteArray(0);
        }

        const auto stream = reference.OpenReadAsync().get();

        if (g_thumbnail && stream.Size() == env->GetArrayLength(g_thumbnail)) {
            return g_thumbnail;
        }

        if (g_thumbnail) {
            env->DeleteGlobalRef(g_thumbnail);
            g_thumbnail = nullptr;
        }

        const auto reader = DataReader(stream.GetInputStreamAt(0));
        const auto u_size = static_cast<uint32_t>(stream.Size());
        const auto loaded = reader.LoadAsync(u_size).get();

        std::vector<uint8_t> buffer;
        buffer.resize(loaded);
        reader.ReadBytes(buffer);

        const auto j_size = static_cast<jsize>(u_size);
        const auto j_buffer = reinterpret_cast<const jbyte*>(buffer.data());
        const auto array = env->NewByteArray(j_size);
        env->SetByteArrayRegion(array, 0, j_size, j_buffer);

        g_thumbnail = reinterpret_cast<jbyteArray>(env->NewGlobalRef(array));
        env->DeleteLocalRef(array);
        return g_thumbnail;
    }
}