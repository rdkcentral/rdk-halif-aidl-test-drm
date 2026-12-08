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
#ifndef RDK_CLEARKEY_DRM_FACTORY_H
#define RDK_CLEARKEY_DRM_FACTORY_H

#include <com/rdk/hal/drm/BnDrmFactory.h>

#include <string>

namespace rdk::clearkey {

class ClearKeyDrmFactory : public ::com::rdk::hal::drm::BnDrmFactory {
public:
    using Status = ::android::binder::Status;

    // Service manager name for the given instance, e.g. "clearkey".
    static std::string serviceName(const std::string& instance);

    Status createDrmPlugin(const ::com::rdk::hal::drm::Uuid& uuid,
            const std::string& appPackageName,
            ::android::sp<::com::rdk::hal::drm::IDrmPlugin>* _aidl_return) override;
    Status createCryptoPlugin(const ::com::rdk::hal::drm::Uuid& uuid,
            const std::vector<uint8_t>& initData,
            ::android::sp<::com::rdk::hal::drm::ICryptoPlugin>* _aidl_return) override;
    Status getSupportedCryptoSchemes(::com::rdk::hal::drm::CryptoSchemes* _aidl_return) override;
};

}  // namespace rdk::clearkey

#endif
