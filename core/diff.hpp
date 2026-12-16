#pragma once

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct DriftItem {
    std::string kind;
    std::string path;
    std::string expected;
    std::string got;
    bool breaking = false;
};

std::vector<DriftItem> find_drift(const json& old_payload, const json& new_payload, const std::string& path = "$");