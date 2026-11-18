#ifndef _PROTOXL_REF_SCHEMA_H
#define _PROTOXL_REF_SCHEMA_H

#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// Schema table from gen_ref_schema.py, the software stand-in for the schema ROM that tells LEN fields apart.

namespace protoxl {
namespace ref {

// Field kinds.  Must match the K_* constants in gen_ref_schema.py.
enum FieldKind : uint8_t {
    KIND_SCALAR     = 0,
    KIND_STRING     = 1,   // string or bytes
    KIND_SUBMSG     = 2,
    KIND_PACKED     = 3,   // packed repeated numeric
    KIND_REP_STRING = 4,   // repeated string/bytes: one record per element
    KIND_REP_SUBMSG = 5,   // repeated submessage: one record per element
};

struct SchemaField {
    uint32_t num   = 0;
    uint8_t  ftype = 0;
    uint8_t  vtype = 0;
    uint8_t  kind  = KIND_SCALAR;
    int32_t  child = -1;   // message id for submessage kinds
    uint32_t dst_offset = 0;  // byte offset in the host struct; task 4 fills it
    std::string name;
};

struct SchemaMsg {
    uint32_t id = 0;
    std::string name;
    std::unordered_map<uint32_t, SchemaField> by_num;
};

struct Schema {
    std::vector<SchemaMsg> msgs;
    std::vector<std::pair<uint32_t, std::string>> roots;
    std::unordered_map<std::string, uint32_t> id_by_name;

    const SchemaField* find(uint32_t msg_id, uint32_t field_num) const {
        if (msg_id >= msgs.size()) return nullptr;
        auto it = msgs[msg_id].by_num.find(field_num);
        return it == msgs[msg_id].by_num.end() ? nullptr : &it->second;
    }

    // Accepts a bare message name ("M1") or a fully-qualified one.
    int32_t root_id(const std::string& want) const {
        auto it = id_by_name.find(want);
        if (it != id_by_name.end()) return (int32_t)it->second;
        for (const auto& kv : id_by_name) {
            const std::string& fqn = kv.first;
            size_t dot = fqn.rfind('.');
            if (dot != std::string::npos && fqn.substr(dot + 1) == want)
                return (int32_t)kv.second;
        }
        return -1;
    }
};

inline bool load_schema(const std::string& path, Schema& out, std::string& err) {
    std::ifstream in(path);
    if (!in) { err = "cannot open schema " + path; return false; }

    std::string line;
    SchemaMsg* cur = nullptr;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        char tag;
        ss >> tag;
        if (tag == 'N') {
            size_t n; ss >> n;
            out.msgs.resize(n);
        } else if (tag == 'M') {
            uint32_t id; std::string name; size_t nf;
            ss >> id >> name >> nf;
            if (id >= out.msgs.size()) out.msgs.resize(id + 1);
            cur = &out.msgs[id];
            cur->id = id;
            cur->name = name;
            out.id_by_name[name] = id;
        } else if (tag == 'F') {
            if (!cur) { err = "F record before M record"; return false; }
            SchemaField f;
            int ftype, vtype, kind;
            ss >> f.num >> ftype >> vtype >> kind >> f.child >> f.name;
            f.ftype = (uint8_t)ftype;
            f.vtype = (uint8_t)vtype;
            f.kind  = (uint8_t)kind;
            cur->by_num[f.num] = f;
        } else if (tag == 'R') {
            uint32_t id; std::string name;
            ss >> id >> name;
            out.roots.emplace_back(id, name);
        }
    }
    if (out.msgs.empty()) { err = "schema " + path + " has no messages"; return false; }
    return true;
}

}  // namespace ref
}  // namespace protoxl

#endif
