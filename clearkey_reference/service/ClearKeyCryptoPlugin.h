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
#ifndef RDK_CLEARKEY_CRYPTO_PLUGIN_H
#define RDK_CLEARKEY_CRYPTO_PLUGIN_H

#include <com/rdk/hal/drm/BnCryptoPlugin.h>

#include <mutex>
#include <string>

namespace rdk::clearkey {

class ClearKeyCryptoPlugin : public ::com::rdk::hal::drm::BnCryptoPlugin {
public:
    using Status = ::android::binder::Status;
    using Bytes = std::vector<uint8_t>;

    // A non-empty sessionId binds the plugin to a MediaDrm session at creation.
    explicit ClearKeyCryptoPlugin(const Bytes& sessionId = Bytes());

    Status decrypt(const ::com::rdk::hal::drm::DecryptArgs& args, int32_t* _aidl_return) override;
    Status notifyResolution(int32_t width, int32_t height) override;
    Status requiresSecureDecoderComponent(
            const std::string& mime, bool* _aidl_return) override;
    Status setMediaDrmSession(const Bytes& sessionId) override;

private:
    std::mutex mMutex;
    Bytes mSessionId;
};

}  // namespace rdk::clearkey

#endif
