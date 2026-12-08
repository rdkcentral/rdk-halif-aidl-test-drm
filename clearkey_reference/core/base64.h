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
#ifndef RDK_CLEARKEY_BASE64_H
#define RDK_CLEARKEY_BASE64_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rdk::clearkey {

// Unpadded base64url, as used by JSON Web Key / W3C ClearKey messages.
std::string base64UrlEncode(const uint8_t* data, size_t size);

// Accepts base64 and base64url alphabets with or without '=' padding.
bool base64Decode(const std::string& text, std::vector<uint8_t>* out);

}  // namespace rdk::clearkey

#endif
