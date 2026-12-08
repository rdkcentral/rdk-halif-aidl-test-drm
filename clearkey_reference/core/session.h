/*
 * If not stated otherwise in this file or this component's LICENSE file the
 * following copyright and licenses apply:
 *
 * Copyright 2025 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef RDK_CLEARKEY_SESSION_H
#define RDK_CLEARKEY_SESSION_H

#include <cstddef>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "error.h"
#include "license.h"

namespace rdk::clearkey {

// Process-wide session table shared by every DRM plugin and crypto plugin
// instance, so that a crypto plugin can resolve a MediaDrm session ID.
class SessionLibrary {
public:
    static constexpr size_t kMaxSessions = 16;

    static SessionLibrary& instance();

    Err open(Bytes* sessionId);
    Err close(const Bytes& sessionId);
    bool contains(const Bytes& sessionId);
    size_t count();

    Err addKeys(const Bytes& sessionId, const std::vector<KeyEntry>& keys);
    Err removeKeys(const Bytes& sessionId);
    Err keyCount(const Bytes& sessionId, size_t* count);
    Err findKey(const Bytes& sessionId, const Bytes& keyId, Bytes* key);

    // Offline (persistent) licenses are kept in memory for the life of the process.
    Err storeOfflineKeys(const std::vector<KeyEntry>& keys, Bytes* keySetId);
    Err offlineKeyIds(const Bytes& keySetId, std::vector<Bytes>* keyIds);
    Err releaseOfflineKeys(const Bytes& keySetId);

    Err setCipherAlgorithm(const Bytes& sessionId, const std::string& algorithm);
    Err setMacAlgorithm(const Bytes& sessionId, const std::string& algorithm);
    Err setPlaybackId(const Bytes& sessionId, const std::string& playbackId);
    Err getCipherAlgorithm(const Bytes& sessionId, std::string* algorithm);
    Err getMacAlgorithm(const Bytes& sessionId, std::string* algorithm);

private:
    struct Session {
        std::map<Bytes, Bytes> keys;
        std::string cipherAlgorithm = "AES/CTR/NoPadding";
        std::string macAlgorithm = "HmacSHA256";
        std::string playbackId;
    };

    Session* find(const Bytes& sessionId);

    std::mutex mMutex;
    std::map<Bytes, Session> mSessions;
    std::map<Bytes, std::vector<KeyEntry>> mOfflineLicenses;
};

}  // namespace rdk::clearkey

#endif
