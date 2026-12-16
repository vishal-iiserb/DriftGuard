#include "diff.hpp"

namespace {

std::string get_type_name(const nlohmann::json& val) {
    if (val.is_null()) return "null";
    if (val.is_boolean()) return "bool";
    if (val.is_number_integer()) return "int";
    if (val.is_number_float()) return "float";
    if (val.is_string()) return "string";
    if (val.is_array()) return "array";
    if (val.is_object()) return "object";
    return "unknown";
}

} // namespace

std::vector<DriftItem> find_drift(
    const nlohmann::json& old_payload,
    const nlohmann::json& new_payload,
    const std::string& path
) {
    std::vector<DriftItem> items;

    if (!old_payload.is_object() || !new_payload.is_object()) {
        std::string old_t = get_type_name(old_payload);
        std::string new_t = get_type_name(new_payload);
        if (old_t != new_t) {
            items.push_back({"type_changed", path, old_t, new_t, true});
        }
        return items;
    }

    for (const auto& [key, old_val] : old_payload.items()) {
        std::string next_path = path + "." + key;

        if (!new_payload.contains(key)) {
            items.push_back({"missing_key", next_path, get_type_name(old_val), "none", true});
            continue;
        }

        const auto& new_val = new_payload[key];
        std::string old_t = get_type_name(old_val);
        std::string new_t = get_type_name(new_val);

        if (old_t != new_t) {
            // Widening int to float is usually safe; other type shifts break strict parsers
            bool is_breaking = !(old_t == "int" && new_t == "float");
            items.push_back({"type_changed", next_path, old_t, new_t, is_breaking});
        } else if (old_val.is_object()) {
            auto nested = find_drift(old_val, new_val, next_path);
            items.insert(items.end(), nested.begin(), nested.end());
        }
    }

    return items;
}