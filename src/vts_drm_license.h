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
#ifndef VTS_DRM_LICENSE_H
#define VTS_DRM_LICENSE_H

#include <cstdint>
#include <string>
#include <vector>

bool vts_drm_license_uses_http(const char* level, bool* useHttp);
bool vts_drm_request_http_license(
        const char* level,
        const std::vector<uint8_t>& request,
        std::vector<uint8_t>* response);
bool vts_drm_request_http_post(
        const std::string& url,
        const std::string& contentType,
        long timeoutSeconds,
        const std::vector<uint8_t>& request,
        std::vector<uint8_t>* response);

#endif
