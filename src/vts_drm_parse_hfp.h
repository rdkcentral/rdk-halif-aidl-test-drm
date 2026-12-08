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
#ifndef VTS_DRM_PARSE_HFP_H
#define VTS_DRM_PARSE_HFP_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include <ut.h>
#include <ut_kvp.h>

struct DrmHfpCryptoSchemes {
    std::vector<std::array<uint8_t, 16>> uuids;
    std::vector<std::string> supportedContainerMimeTypes;
};

// Reads DRM HFP values from an already-loaded KVP profile instance.
UT_status_t vts_drm_parse_hfp(
        ut_kvp_instance_t* instance, const std::string& drmPath, DrmHfpCryptoSchemes* hfp);

#endif
