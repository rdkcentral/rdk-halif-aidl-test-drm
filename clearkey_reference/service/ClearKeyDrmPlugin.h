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
#ifndef RDK_CLEARKEY_DRM_PLUGIN_H
#define RDK_CLEARKEY_DRM_PLUGIN_H

#include <com/rdk/hal/drm/BnDrmPlugin.h>
#include <com/rdk/hal/drm/IDrmPluginListener.h>

#include <mutex>
#include <set>
#include <string>

namespace rdk::clearkey {

class ClearKeyDrmPlugin : public ::com::rdk::hal::drm::BnDrmPlugin {
public:
    using Status = ::android::binder::Status;
    using Bytes = std::vector<uint8_t>;

    ~ClearKeyDrmPlugin() override;

    Status closeSession(const Bytes& sessionId) override;
    Status decrypt(const Bytes& sessionId, const Bytes& keyId, const Bytes& input,
            const Bytes& iv, Bytes* _aidl_return) override;
    Status encrypt(const Bytes& sessionId, const Bytes& keyId, const Bytes& input,
            const Bytes& iv, Bytes* _aidl_return) override;
    Status getHdcpLevels(::com::rdk::hal::drm::HdcpLevels* _aidl_return) override;
    Status getKeyRequest(const Bytes& scope, const Bytes& initData, const std::string& mimeType,
            ::com::rdk::hal::drm::KeyType keyType,
            const std::vector<::com::rdk::hal::drm::KeyValue>& optionalParameters,
            ::com::rdk::hal::drm::KeyRequest* _aidl_return) override;
    Status getMetrics(std::vector<::com::rdk::hal::drm::DrmMetricGroup>* _aidl_return) override;
    Status getNumberOfSessions(::com::rdk::hal::drm::NumberOfSessions* _aidl_return) override;
    Status getPropertyByteArray(const std::string& propertyName, Bytes* _aidl_return) override;
    Status getPropertyString(const std::string& propertyName, std::string* _aidl_return) override;
    Status getProvisionRequest(const std::string& certificateType,
            const std::string& certificateAuthority,
            ::com::rdk::hal::drm::ProvisionRequest* _aidl_return) override;
    Status getSecurityLevel(const Bytes& sessionId,
            ::com::rdk::hal::drm::SecurityLevel* _aidl_return) override;
    Status openSession(::com::rdk::hal::drm::SecurityLevel securityLevel,
            Bytes* _aidl_return) override;
    Status provideKeyResponse(const Bytes& scope, const Bytes& response,
            ::com::rdk::hal::drm::KeySetId* _aidl_return) override;
    Status provideProvisionResponse(const Bytes& response,
            ::com::rdk::hal::drm::ProvideProvisionResponseResult* _aidl_return) override;
    Status queryKeyStatus(const Bytes& sessionId,
            std::vector<::com::rdk::hal::drm::KeyValue>* _aidl_return) override;
    Status removeKeys(const Bytes& sessionId) override;
    Status requiresSecureDecoder(const std::string& mime,
            ::com::rdk::hal::drm::SecurityLevel level, bool* _aidl_return) override;
    Status setCipherAlgorithm(const Bytes& sessionId, const std::string& algorithm) override;
    Status setListener(
            const ::android::sp<::com::rdk::hal::drm::IDrmPluginListener>& listener) override;
    Status setMacAlgorithm(const Bytes& sessionId, const std::string& algorithm) override;
    Status setPlaybackId(const Bytes& sessionId, const std::string& playbackId) override;
    Status setPropertyByteArray(const std::string& propertyName, const Bytes& value) override;
    Status setPropertyString(const std::string& propertyName, const std::string& value) override;
    Status sign(const Bytes& sessionId, const Bytes& keyId, const Bytes& message,
            Bytes* _aidl_return) override;
    Status signRSA(const Bytes& sessionId, const std::string& algorithm, const Bytes& message,
            const Bytes& wrappedKey, Bytes* _aidl_return) override;
    Status verify(const Bytes& sessionId, const Bytes& keyId, const Bytes& message,
            const Bytes& signature, bool* _aidl_return) override;

private:
    ::android::sp<::com::rdk::hal::drm::IDrmPluginListener> listener();
    std::string takeTestError();

    std::mutex mMutex;
    ::android::sp<::com::rdk::hal::drm::IDrmPluginListener> mListener;
    std::string mTestError;
    // Sessions opened through this plugin; closed when the plugin is destroyed.
    std::set<Bytes> mOwnedSessions;
};

}  // namespace rdk::clearkey

#endif
