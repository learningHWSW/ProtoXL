#pragma once
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <cstring>
#include "workload.h"

// Forward declaration of resolve_enum() provided by the generated runtime_parser.h.
#if defined(RESOLVE_ENUM_AVAILABLE)
std::string resolve_enum(const std::string& val_str);
#endif

class RuntimeIncParser {
public:
    // -----------------------------------------------------------------------
    // Public entry point
    // -----------------------------------------------------------------------
    // -----------------------------------------------------------------------
    // Pre-reserve: scan _Reserve_F1 and call vector::reserve() on each field
    // before parse_and_set() fills data. Eliminates realloc during push_back.
    // -----------------------------------------------------------------------
    static void parse_and_reserve(
        const std::string& filepath,
        const std::string& reserve_func,
        void* base_obj,
        const std::vector<FieldEntry>& table)
    {
        std::ifstream file(filepath);
        if (!file.is_open()) return;  // no-op if _Reserve_F1 is not defined

        std::string line;
        bool in_func    = false;
        int  brace_depth = 0;
        std::map<std::string, std::string> vars;
        vars["message"] = "";

        while (std::getline(file, line)) {
            // Trim leading whitespace
            size_t s0 = line.find_first_not_of(" \t");
            if (s0 == std::string::npos) continue;
            line = line.substr(s0);

            // Strip line comments
            size_t cp = std::string::npos;
            bool in_str = false;
            for (size_t i = 0; i < line.size(); ++i) {
                if (line[i] == '"' && (i == 0 || line[i-1] != '\\')) in_str = !in_str;
                if (!in_str && line[i] == '/' && i+1 < line.size() && line[i+1] == '/') {
                    cp = i; break;
                }
            }
            if (cp != std::string::npos) line = line.substr(0, cp);
            if (line.empty()) continue;

            if (!in_func) {
                if (line.find("int " + reserve_func + "(") != std::string::npos) {
                    in_func    = true;
                    brace_depth = count_char(line, '{') - count_char(line, '}');
                }
                continue;
            }

            brace_depth += count_unquoted_char(line, '{') - count_unquoted_char(line, '}');
            if (brace_depth <= 0) break;

            // Pattern A: message->mutable_FIELD()->Reserve(N);
            size_t mut_pos = line.find("->mutable_");
            size_t res_pos = line.find("->Reserve(");
            if (mut_pos != std::string::npos && res_pos != std::string::npos && mut_pos < res_pos) {
                size_t fs = mut_pos + 10;
                size_t pp = line.find('(', fs);
                if (pp == std::string::npos || pp >= res_pos) continue;
                std::string field_name = line.substr(fs, pp - fs);
                trim(field_name);

                // parent variable
                std::string parent_obj = line.substr(0, mut_pos);
                trim_trailing(parent_obj);
                std::string fqn = vars.count(parent_obj) ? vars[parent_obj] + field_name : field_name;

                size_t res_pp = res_pos + 10;
                size_t res_ep = line.find(')', res_pp);
                if (res_ep == std::string::npos) continue;
                std::string count_str = line.substr(res_pp, res_ep - res_pp);
                trim(count_str);
                if (count_str.empty()) continue;

                try {
                    size_t count = (size_t)std::stoull(count_str);
                    const FieldEntry* e = find_entry(table, fqn);
                    if (e) {
                        void* fp = static_cast<uint8_t*>(base_obj) + e->offset;
                        reserve_field(fp, *e, count);
                    }
                } catch (...) {}
                continue;
            }

            // Pattern B: mutable_ navigation (track var→fqn for nested submsg)
            if (mut_pos != std::string::npos && line.find("=") != std::string::npos) {
                size_t eq_pos = line.find("=");
                std::string lhs = line.substr(0, eq_pos);
                trim_trailing(lhs);
                size_t last_sp = lhs.find_last_of(" *");
                std::string var_name = lhs.substr(last_sp + 1);
                size_t fs = mut_pos + 10;
                size_t pp = line.find('(', fs);
                std::string field_name = line.substr(fs, pp - fs);
                std::string parent_str = line.substr(eq_pos + 1);
                trim(parent_str);
                size_t ap = parent_str.find("->mutable_");
                std::string parent_obj = parent_str.substr(0, ap);
                trim_trailing(parent_obj);
                vars[var_name] = vars[parent_obj] + field_name + ".";
            }
        }
    }

    static void parse_and_set(
        const std::string& filepath,
        const std::string& target_func,
        void* base_obj,
        const std::vector<FieldEntry>& table)
    {
        std::ifstream file(filepath);
        if (!file.is_open())
            throw std::runtime_error("Failed to open " + filepath);

        // ── state ───────────────────────────────────────────────────────────
        std::string line;
        bool in_target_func = false;
        int  brace_depth    = 0;
        bool array_seen_comma = true;
        bool array_last_was_string = false;

        // Variable → FQN prefix (root: "message" → "")
        std::map<std::string, std::string> vars;
        vars["message"] = "";

        // Variable → actual raw pointer to a submessage element.
        // Non-null only for variables bound by add_<field>() returning a new element.
        // Used when the variable's context is a FT_REPEATED_SUBMSG element rather
        // than the root base_obj.
        std::map<std::string, void*> var_ptrs;

        // Flat (scalar) static arrays: name → [val, val, ...]
        std::map<std::string, std::vector<std::string>> static_arrays;
        // Struct static arrays: name → [ [f0,f1,...], [f0,f1,...], ... ]
        std::map<std::string, std::vector<std::vector<std::string>>> struct_arrays;

        std::string collecting_array_name;
        bool in_static_array        = false;   // collecting scalar array
        bool in_struct_array        = false;   // collecting struct array
        bool in_struct_array_elem   = false;   // inside a single struct element {…}
        int  struct_elem_brace      = 0;       // depth relative to struct array open-brace
        std::vector<std::string> cur_struct_elem;  // values of current struct element

        // ── scan ────────────────────────────────────────────────────────────
        while (std::getline(file, line)) {
            // Trim leading whitespace
            size_t s0 = line.find_first_not_of(" \t");
            if (s0 == std::string::npos) continue;
            line = line.substr(s0);

            // Strip comments
            size_t comment_pos = std::string::npos;
            bool in_str = false;
            for (size_t i = 0; i < line.size(); ++i) {
                if (line[i] == '"' && (i == 0 || line[i-1] != '\\')) {
                    in_str = !in_str;
                }
                if (!in_str && line[i] == '/' && i + 1 < line.size() && line[i+1] == '/') {
                    comment_pos = i;
                    break;
                }
            }
            if (comment_pos != std::string::npos) {
                line = line.substr(0, comment_pos);
            }
            if (line.empty()) continue;

            // ── Locate target function ───────────────────────────────────
            if (!in_target_func) {
                if (line.find("int " + target_func + "(") != std::string::npos) {
                    in_target_func = true;
                    brace_depth = count_char(line, '{') - count_char(line, '}');
                }
                continue;
            }

            // ── Struct array collection (multi-line: each element {…}) ──
            if (in_struct_array) {
                // Look for opening of a struct element
                if (!in_struct_array_elem) {
                    size_t ob = find_unquoted_char(line, '{');
                    size_t cb = find_unquoted_char(line, '}');
                    if (ob != std::string::npos && (cb == std::string::npos || ob < cb)) {
                        // Start of a struct element
                        in_struct_array_elem = true;
                        cur_struct_elem.clear();
                        // Values might be on the same line after '{'
                        std::string rest = line.substr(ob + 1);
                        size_t close = find_unquoted_char(rest, '}');
                        if (close != std::string::npos) {
                            // Single-line struct element { v1, v2, ... }
                            parse_array_tokens(rest.substr(0, close), cur_struct_elem, array_seen_comma, array_last_was_string);
                            struct_arrays[collecting_array_name].push_back(cur_struct_elem);
                            cur_struct_elem.clear();
                            in_struct_array_elem = false;
                        } else {
                            parse_array_tokens(rest, cur_struct_elem, array_seen_comma, array_last_was_string);
                        }
                    } else if (cb != std::string::npos) {
                        // Closing brace of the outer array
                        in_struct_array = false;
                    }
                } else {
                    // Continue collecting values for current struct element
                    size_t close = find_unquoted_char(line, '}');
                    if (close != std::string::npos) {
                        parse_array_tokens(line.substr(0, close), cur_struct_elem, array_seen_comma, array_last_was_string);
                        struct_arrays[collecting_array_name].push_back(cur_struct_elem);
                        cur_struct_elem.clear();
                        in_struct_array_elem = false;
                        // Check if the outer array also closes on this line
                        size_t outer_close = find_unquoted_char(line, '}', close + 1);
                        if (outer_close != std::string::npos) {
                            in_struct_array = false;
                        }
                    } else {
                        parse_array_tokens(line, cur_struct_elem, array_seen_comma, array_last_was_string);
                    }
                }
                continue;
            }

            // ── Scalar array collection ──────────────────────────────────
            if (in_static_array) {
                size_t cb = find_unquoted_char(line, '}');
                std::string data_part;
                if (cb != std::string::npos) {
                    data_part      = line.substr(0, cb);
                    in_static_array = false;
                } else {
                    data_part = line;
                }
                parse_array_tokens(data_part, static_arrays[collecting_array_name], array_seen_comma, array_last_was_string);
                continue;
            }

            // ── Static array declaration ─────────────────────────────────
            // Detects: "static const TYPE arr[] = {" (scalar or struct)
            // Must be handled before brace_depth update.
            if (line.find("static const ") != std::string::npos &&
                line.find("[] =") != std::string::npos)
            {
                size_t bracket = line.find("[]");
                if (bracket != std::string::npos) {
                    size_t name_end = line.rfind(' ', bracket - 1);
                    if (name_end == std::string::npos) name_end = 0; else name_end++;
                    collecting_array_name = line.substr(name_end, bracket - name_end);
                    trim(collecting_array_name);

                    // Determine scalar vs struct by checking element type word
                    // If the type word is NOT a C++ primitive integer type, treat as struct.
                    std::string type_word = extract_array_type(line);
                    bool is_struct = !is_scalar_type(type_word);

                    size_t ob = line.find('{', bracket);
                    if (ob != std::string::npos) {
                        if (is_struct) {
                            struct_arrays[collecting_array_name].clear();
                            // Pass the remainder to struct-array logic
                            in_struct_array = true;
                            array_seen_comma = true;
                            array_last_was_string = false;
                            // Simulate as if we just got the line starting after '{'
                            std::string rest = line.substr(ob + 1);
                            // Re-inject rest into struct array parsing by temporarily
                            // building a fake line and falling through — easier to just
                            // handle the rest inline here:
                            size_t inner_ob = rest.find('{');
                            size_t inner_cb = rest.find('}');
                            if (inner_ob != std::string::npos &&
                                (inner_cb == std::string::npos || inner_ob < inner_cb)) {
                                in_struct_array_elem = true;
                                cur_struct_elem.clear();
                                std::string after_ob = rest.substr(inner_ob + 1);
                                size_t cl = after_ob.find('}');
                                if (cl != std::string::npos) {
                                    parse_array_tokens(after_ob.substr(0, cl), cur_struct_elem, array_seen_comma, array_last_was_string);
                                    struct_arrays[collecting_array_name].push_back(cur_struct_elem);
                                    cur_struct_elem.clear();
                                    in_struct_array_elem = false;
                                } else {
                                    parse_array_tokens(after_ob, cur_struct_elem, array_seen_comma, array_last_was_string);
                                }
                            }
                        } else {
                            static_arrays[collecting_array_name].clear();
                            size_t cb = find_unquoted_char(line, '}', ob + 1);
                            if (cb != std::string::npos) {
                                // Single-line
                                array_seen_comma = true;
                                array_last_was_string = false;
                                parse_array_tokens(line.substr(ob + 1, cb - ob - 1),
                                                   static_arrays[collecting_array_name], array_seen_comma, array_last_was_string);
                            } else {
                                array_seen_comma = true;
                                array_last_was_string = false;
                                parse_array_tokens(line.substr(ob + 1),
                                                   static_arrays[collecting_array_name], array_seen_comma, array_last_was_string);
                                in_static_array = true;
                            }
                        }
                    }
                }
                continue;  // do NOT update brace_depth for this line
            }

            // ── Update brace depth ───────────────────────────────────────
            brace_depth += count_unquoted_char(line, '{') - count_unquoted_char(line, '}');
            if (brace_depth <= 0) break;  // end of function

            // ── Pattern 1: mutable_ navigation ──────────────────────────
            // e.g.  M10::M13* v6 = message->mutable_f3();
            size_t mut_pos = line.find("->mutable_");
            if (mut_pos != std::string::npos && line.find("->Add") == std::string::npos) {
                size_t eq_pos = line.find("=");
                if (eq_pos != std::string::npos) {
                    std::string lhs = line.substr(0, eq_pos);
                    trim_trailing(lhs);
                    size_t last_sp = lhs.find_last_of(" *");
                    std::string var_name = lhs.substr(last_sp + 1);

                    size_t fs = mut_pos + 10;
                    size_t pp = line.find("(", fs);
                    std::string field_name = line.substr(fs, pp - fs);

                    std::string parent_obj = line.substr(eq_pos + 1);
                    trim(parent_obj);
                    size_t ap = parent_obj.find("->mutable_");
                    parent_obj = parent_obj.substr(0, ap);
                    trim_trailing(parent_obj);

                    vars[var_name] = vars[parent_obj] + field_name + ".";
                }
                continue;
            }

            // ── Pattern 2: set_ ──────────────────────────────────────────
            // e.g.  message->set_f1(0xd3fU);
            //       s->set_sequence_id(32);
            size_t set_pos = line.find("->set_");
            if (set_pos != std::string::npos) {
                size_t pp = line.find("(", set_pos);
                size_t ep = line.rfind(")");
                std::string obj_name   = line.substr(0, set_pos);
                std::string field_name = line.substr(set_pos + 6, pp - (set_pos + 6));
                std::string val_str    = line.substr(pp + 1, ep - (pp + 1));

                // Check if obj_name has a direct pointer (submessage element context)
                auto pit = var_ptrs.find(obj_name);
                if (pit != var_ptrs.end() && pit->second) {
                    // Set field on the submessage element via the parent FieldEntry's sub_fields
                    std::string fqn_prefix = vars[obj_name]; // e.g. "sequences."
                    // fqn_prefix ends with ".", field_name is "sequence_id"
                    // Strip trailing "." to get the parent field name
                    std::string parent_field = fqn_prefix.empty() ? "" :
                        fqn_prefix.substr(0, fqn_prefix.size() - 1);
                    const FieldEntry* parent_e = find_entry(table, parent_field);
                    if (parent_e && parent_e->type == FT_REPEATED_SUBMSG) {
                        set_value_in_sub(pit->second, parent_e->sub_fields, field_name, val_str);
                    }
                } else {
                    std::string fqn = vars[obj_name] + field_name;
                    set_value(base_obj, table, fqn, val_str);
                }
                continue;
            }

            // ── Pattern 3a: add_all_ (scalar or struct array) ────────────
            // e.g.  message->add_all_fromnodeid(arr, count);    [gnutella]
            //       message->add_all_rows(row_data, N);          [lobster]
            size_t add_all_pos = line.find("->add_all_");
            if (add_all_pos != std::string::npos) {
                size_t fs  = add_all_pos + 10;
                size_t pp  = line.find('(', fs);
                if (pp != std::string::npos) {
                    std::string field_name = line.substr(fs, pp - fs);
                    size_t arg_start = pp + 1;
                    size_t comma     = line.find(',', arg_start);
                    std::string arr_name = comma != std::string::npos
                        ? line.substr(arg_start, comma - arg_start)
                        : line.substr(arg_start, line.rfind(')') - arg_start);
                    trim(arr_name);

                    std::string obj_name = line.substr(0, add_all_pos);
                    trim_trailing(obj_name);
                    std::string fqn = vars[obj_name] + field_name;
                    const FieldEntry* entry = find_entry(table, fqn);

                    if (entry && entry->type == FT_REPEATED_SUBMSG) {
                        // Struct array → push one element per struct instance
                        auto sit = struct_arrays.find(arr_name);
                        if (sit != struct_arrays.end()) {
                            void* field_ptr = static_cast<uint8_t*>(base_obj) + entry->offset;
                            for (const auto& inst : sit->second) {
                                void* elem_ptr = entry->add_element_fn(field_ptr);
                                for (size_t i = 0; i < inst.size() && i < entry->sub_fields.size(); ++i) {
                                    set_value_in_sub(elem_ptr, entry->sub_fields,
                                                     entry->sub_fields[i].name, inst[i]);
                                }
                            }
                        } else {
                            std::cerr << "[Warning] add_all_: struct array '"
                                      << arr_name << "' not found for '" << fqn << "'\n";
                        }
                    } else {
                        // Scalar array → push each value
                        auto it = static_arrays.find(arr_name);
                        if (it != static_arrays.end()) {
                            for (const auto& v : it->second)
                                add_value(base_obj, table, fqn, v);
                        } else {
                            std::cerr << "[Warning] add_all_: scalar array '"
                                      << arr_name << "' not found for '" << fqn << "'\n";
                        }
                    }
                }
                continue;
            }

            // ── Pattern 3b: mutable_<field>()->Add(arr, arr+N) ───────────
            // tinystories: s->mutable_token_ids()->Add(tokens, tokens + 1024);
            if (line.find("->Add(") != std::string::npos &&
                line.find("mutable_") != std::string::npos)
            {
                // Extract: obj->mutable_FIELD()->Add(ARR_NAME, ARR_NAME + COUNT)
                size_t mut  = line.find("->mutable_");
                size_t add  = line.find("->Add(");
                if (mut != std::string::npos && add != std::string::npos && mut < add) {
                    std::string obj_name   = line.substr(0, mut);
                    trim_trailing(obj_name);
                    size_t fs = mut + 10;
                    size_t pp = line.find("(", fs);
                    std::string field_name = line.substr(fs, pp - fs);

                    // Parse Add(arr_name, ...) first argument
                    size_t add_pp = line.find('(', add + 5);
                    size_t add_ep = line.rfind(')');
                    size_t add_comma = line.find(',', add_pp + 1);
                    std::string arr_name = add_comma != std::string::npos
                        ? line.substr(add_pp + 1, add_comma - add_pp - 1)
                        : line.substr(add_pp + 1, add_ep - add_pp - 1);
                    trim(arr_name);

                    auto pit = var_ptrs.find(obj_name);
                    if (pit != var_ptrs.end() && pit->second) {
                        // obj is a submessage element — fill field within that element
                        std::string parent_field = vars[obj_name];
                        if (!parent_field.empty() && parent_field.back() == '.')
                            parent_field.pop_back();
                        const FieldEntry* parent_e = find_entry(table, parent_field);
                        if (parent_e && parent_e->type == FT_REPEATED_SUBMSG) {
                            const FieldEntry* sub_e = find_in_sub(parent_e->sub_fields, field_name);
                            if (sub_e) {
                                void* elem_ptr = pit->second;
                                void* sub_field_ptr = static_cast<uint8_t*>(elem_ptr) + sub_e->offset;
                                auto sit = static_arrays.find(arr_name);
                                if (sit != static_arrays.end()) {
                                    for (const auto& v : sit->second)
                                        add_value_to_ptr(sub_field_ptr, *sub_e, v);
                                }
                            }
                        }
                    } else {
                        // Root-level field
                        std::string fqn = vars[obj_name] + field_name;
                        auto sit = static_arrays.find(arr_name);
                        if (sit != static_arrays.end()) {
                            for (const auto& v : sit->second)
                                add_value(base_obj, table, fqn, v);
                        }
                    }
                }
                continue;
            }
            // ── Pattern 3c: range-based for loop for array push ──────────
            // e.g. for(const char* val : ip_data_0) message->add_ip(val);
            size_t for_pos = line.find("for(");
            if (for_pos == std::string::npos) for_pos = line.find("for (");
            if (for_pos != std::string::npos && line.find(":") != std::string::npos) {
                size_t colon_pos = line.find(":");
                size_t rparen_pos = line.find(")", colon_pos);
                if (colon_pos != std::string::npos && rparen_pos != std::string::npos) {
                    std::string arr_name = line.substr(colon_pos + 1, rparen_pos - colon_pos - 1);
                    trim(arr_name);
                    
                    size_t add_pos = line.find("->add_", rparen_pos);
                    if (add_pos != std::string::npos) {
                        size_t pp = line.find("(", add_pos);
                        std::string obj_name = line.substr(rparen_pos + 1, add_pos - (rparen_pos + 1));
                        trim(obj_name);
                        std::string field_name = line.substr(add_pos + 6, pp - (add_pos + 6));
                        
                        std::string fqn = vars[obj_name] + field_name;
                        
                        auto it = static_arrays.find(arr_name);
                        if (it != static_arrays.end()) {
                            //std::cout << "[DEBUG] for-loop: array '" << arr_name << "' found with " << it->second.size() << " elements. fqn='" << fqn << "'\n";
                            for (const auto& v : it->second) {
                                add_value(base_obj, table, fqn, v);
                            }
                        } else {
                            std::cerr << "[Warning] for-loop: array '" << arr_name << "' not found\n";
                        }
                        continue;
                    }
                }
            }

            // ── Pattern 3d: add_ with lhs assignment (submessage factory) ──
            // e.g.  auto* s = message->add_sequences();
            size_t add_pos = line.find("->add_");
            if (add_pos != std::string::npos) {
                size_t eq_pos = line.find("=");
                if (eq_pos != std::string::npos) {
                    std::string lhs = line.substr(0, eq_pos);
                    trim_trailing(lhs);
                    size_t last_sp = lhs.find_last_of(" *");
                    std::string var_name = lhs.substr(last_sp + 1);

                    size_t fs = add_pos + 6;
                    size_t pp = line.find("(", fs);
                    std::string field_name = line.substr(fs, pp - fs);

                    std::string parent_str = line.substr(eq_pos + 1);
                    trim(parent_str);
                    size_t apos = parent_str.find("->add_");
                    std::string parent_obj = parent_str.substr(0, apos);
                    trim_trailing(parent_obj);

                    std::string fqn = vars[parent_obj] + field_name;
                    vars[var_name] = fqn + ".";

                    // If the field is FT_REPEATED_SUBMSG, add an element and track pointer
                    const FieldEntry* entry = find_entry(table, fqn);
                    if (entry && entry->type == FT_REPEATED_SUBMSG && entry->add_element_fn) {
                        void* field_ptr = static_cast<uint8_t*>(base_obj) + entry->offset;
                        void* elem_ptr  = entry->add_element_fn(field_ptr);
                        var_ptrs[var_name] = elem_ptr;
                    } else {
                        var_ptrs[var_name] = nullptr;
                    }
                } else {
                    // add_ without assignment: scalar add (string/bytes)
                    size_t pp  = line.find("(", add_pos);
                    size_t ep  = line.rfind(")");
                    std::string obj_name   = line.substr(0, add_pos);
                    std::string field_name = line.substr(add_pos + 6, pp - (add_pos + 6));
                    std::string val_str    = line.substr(pp + 1, ep - (pp + 1));
                    std::string fqn = vars[obj_name] + field_name;
                    add_value(base_obj, table, fqn, val_str);
                }
                continue;
            }

            // ── Pattern 4: Reserve() — ignore ────────────────────────────
            // e.g.  s->mutable_token_ids()->Reserve(1024);
            if (line.find("->Reserve(") != std::string::npos) continue;
        }
    }

private:
    // -----------------------------------------------------------------------
    // Helpers
    // -----------------------------------------------------------------------
    static int count_char(const std::string& str, char c) {
        int n = 0;
        for (char ch : str) if (ch == c) n++;
        return n;
    }

    // -----------------------------------------------------------------------
    // reserve_field: calls vector::reserve(count) for repeated/packed fields
    // -----------------------------------------------------------------------
    static void reserve_field(void* field_ptr, const FieldEntry& entry, size_t count) {
        switch (entry.type) {
            case FT_INT32_PACKED: case FT_UINT32_PACKED:
            case FT_SINT32_PACKED: case FT_FIXED32_PACKED:
            case FT_SFIXED32_PACKED: case FT_FLOAT_PACKED:
                static_cast<std::vector<uint32_t>*>(field_ptr)->reserve(count); break;
            case FT_INT64_PACKED: case FT_UINT64_PACKED:
            case FT_SINT64_PACKED: case FT_FIXED64_PACKED:
            case FT_SFIXED64_PACKED: case FT_DOUBLE_PACKED:
                static_cast<std::vector<uint64_t>*>(field_ptr)->reserve(count); break;
            case FT_REPEATED_STRING: case FT_REPEATED_BYTES:
                static_cast<std::vector<std::string>*>(field_ptr)->reserve(count); break;
            case FT_BOOL_PACKED:
                static_cast<std::vector<bool>*>(field_ptr)->reserve(count); break;
            case FT_ENUM_PACKED:
                static_cast<std::vector<int32_t>*>(field_ptr)->reserve(count); break;
            default: break;  // scalar/submsg fields: no reserve needed
        }
    }



    static size_t find_unquoted_char(const std::string& str, char c, size_t pos = 0) {
        bool in_quotes = false;
        bool escape = false;
        for (size_t i = pos; i < str.length(); ++i) {
            if (escape) {
                escape = false;
                continue;
            }
            if (str[i] == '\\') {
                escape = true;
                continue;
            }
            if (str[i] == '"') {
                in_quotes = !in_quotes;
                continue;
            }
            if (!in_quotes && str[i] == c) return i;
        }
        return std::string::npos;
    }

    static int count_unquoted_char(const std::string& str, char c) {
        int n = 0;
        bool in_quotes = false;
        bool escape = false;
        for (size_t i = 0; i < str.length(); ++i) {
            if (escape) {
                escape = false;
                continue;
            }
            if (str[i] == '\\') {
                escape = true;
                continue;
            }
            if (str[i] == '"') {
                in_quotes = !in_quotes;
                continue;
            }
            if (!in_quotes && str[i] == c) n++;
        }
        return n;
    }

    static void trim(std::string& s) {
        size_t l = s.find_first_not_of(" \t");
        if (l == std::string::npos) { s.clear(); return; }
        s = s.substr(l, s.find_last_not_of(" \t") - l + 1);
    }

    static void trim_trailing(std::string& s) {
        size_t r = s.find_last_not_of(" \t");
        if (r == std::string::npos) s.clear();
        else s = s.substr(0, r + 1);
    }

    // Extract the element type name from a static array declaration line.
    // e.g. "static const uint32_t fromnodeid_data_0[] = {" → "uint32_t"
    // e.g. "static const RawRowData row_data[] = {"         → "RawRowData"
    static std::string extract_array_type(const std::string& line) {
        // "static const TYPE name[] = {"
        size_t sc = line.find("static const ");
        if (sc == std::string::npos) return "";
        size_t ts = sc + 13; // len("static const ")
        size_t te = line.find(' ', ts);
        if (te == std::string::npos) return "";
        return line.substr(ts, te - ts);
    }

    // Returns true if the type is a C++ built-in integer/float type.
    static bool is_scalar_type(const std::string& t) {
        return t == "uint8_t"  || t == "int8_t"
            || t == "uint16_t" || t == "int16_t"
            || t == "uint32_t" || t == "int32_t"
            || t == "uint64_t" || t == "int64_t"
            || t == "int"      || t == "unsigned"
            || t == "float"    || t == "double"
            || t == "bool"     || t == "char" || t == "char*";
    }

    static void parse_array_tokens(const std::string& data, std::vector<std::string>& out,
                                   bool& seen_comma, bool& last_was_string) {
        size_t pos = 0, len = data.size();

        auto extract_inner = [](const std::string& s) -> std::string {
            if (s.size() >= 4 && s[0] == 'R' && s[1] == '"') {
                size_t delim_end = s.find('(', 2);
                if (delim_end != std::string::npos) {
                    std::string delim = s.substr(2, delim_end - 2);
                    std::string close_seq = ")" + delim + "\"";
                    if (s.size() >= delim_end + 1 + close_seq.size() &&
                        s.substr(s.size() - close_seq.size()) == close_seq) {
                        return s.substr(delim_end + 1, s.size() - (delim_end + 1) - close_seq.size());
                    }
                }
            } else if (s.size() >= 2 && s[0] == '"' && s.back() == '"') {
                return s.substr(1, s.size() - 2);
            }
            return s;
        };

        while (pos < len) {
            bool found_comma_in_whitespace = false;
            while (pos < len && (data[pos]==' '||data[pos]=='\t'||
                                  data[pos]==','||data[pos]=='\n'||data[pos]=='\r')) {
                if (data[pos] == ',') {
                    found_comma_in_whitespace = true;
                }
                pos++;
            }
            
            if (found_comma_in_whitespace) {
                seen_comma = true;
            }

            if (pos >= len) break;

            size_t ts = pos;
            std::string current_token = "";
            bool is_string_literal = false;
            
            // Check for C++ raw string literal R"delim(...)delim"
            if (pos + 1 < len && data[pos] == 'R' && data[pos+1] == '"') {
                size_t delim_start = pos + 2;
                size_t delim_end = data.find('(', delim_start);
                if (delim_end != std::string::npos) {
                    std::string delim = data.substr(delim_start, delim_end - delim_start);
                    std::string close_seq = ")" + delim + "\"";
                    size_t end_pos = data.find(close_seq, delim_end + 1);
                    if (end_pos != std::string::npos) {
                        pos = end_pos + close_seq.length();
                        current_token = data.substr(ts, pos - ts);
                        is_string_literal = true;
                    }
                }
            }
            
            if (!is_string_literal && data[pos] == '"') {
                pos++;
                while (pos < len && data[pos] != '"') {
                    if (data[pos] == '\\' && pos + 1 < len) pos++;
                    pos++;
                }
                if (pos < len) pos++; // closing quote
                current_token = data.substr(ts, pos - ts);
                is_string_literal = true;
            } else if (!is_string_literal) {
                while (pos < len && data[pos]!=',' && data[pos]!=' ' &&
                       data[pos]!='\t' && data[pos]!='\n' && data[pos]!='\r')
                    pos++;
                if (pos > ts) {
                    current_token = data.substr(ts, pos - ts);
                    while (!current_token.empty() && (current_token.back()=='U'||current_token.back()=='u'||
                                             current_token.back()=='L'||current_token.back()=='l'||
                                             current_token.back()=='f'||current_token.back()=='F'))
                        current_token.pop_back();
                }
            }

            if (!current_token.empty()) {
                if (!seen_comma && !out.empty() && is_string_literal && last_was_string) {
                    std::string prev_inner = extract_inner(out.back());
                    std::string curr_inner = extract_inner(current_token);
                    out.back() = "R\"RAW_STR_CONCAT_XYZ(" + prev_inner + curr_inner + ")RAW_STR_CONCAT_XYZ\"";
                } else {
                    out.push_back(current_token);
                    last_was_string = is_string_literal;
                    seen_comma = false;
                }
            }
        }
    }

    // -----------------------------------------------------------------------
    // Table lookup
    // -----------------------------------------------------------------------
    static const FieldEntry* find_entry(const std::vector<FieldEntry>& table,
                                        const std::string& fqn)
    {
        for (const auto& e : table)
            if (e.name == fqn) return &e;
        return nullptr;
    }

    static const FieldEntry* find_in_sub(const std::vector<FieldEntry>& sub_fields,
                                         const std::string& name)
    {
        for (const auto& e : sub_fields)
            if (e.name == name) return &e;
        return nullptr;
    }

    // -----------------------------------------------------------------------
    // Value coercion (shared by set_value and set_value_in_sub)
    // -----------------------------------------------------------------------
    static void coerce_and_apply(void* field_ptr, const FieldEntry& entry,
                                 std::string val_str, bool repeated)
    {
        // Trim whitespace
        val_str.erase(0, val_str.find_first_not_of(" \t"));
        val_str.erase(val_str.find_last_not_of(" \t") + 1);

        // Check for raw string literal: R"delimiter(content)delimiter"
        if (val_str.size() >= 4 && val_str[0] == 'R' && val_str[1] == '"') {
            size_t delim_end = val_str.find('(', 2);
            if (delim_end != std::string::npos) {
                std::string delim = val_str.substr(2, delim_end - 2);
                std::string close_seq = ")" + delim + "\"";
                if (val_str.size() >= delim_end + 1 + close_seq.size() &&
                    val_str.substr(val_str.size() - close_seq.size()) == close_seq) {
                    val_str = val_str.substr(delim_end + 1, val_str.size() - (delim_end + 1) - close_seq.size());
                }
            }
        } else {
            // Trim standard quotes (only the outermost ones!)
            if (!val_str.empty() && (val_str.front() == '"' || val_str.front() == '\'')) {
                val_str.erase(0, 1);
            }
            if (!val_str.empty() && (val_str.back() == '"' || val_str.back() == '\'')) {
                val_str.pop_back();
            }
            
            // Unescape C++ standard escape sequences for string types
            if (entry.type == FT_STRING || entry.type == FT_BYTES ||
                entry.type == FT_REPEATED_STRING || entry.type == FT_REPEATED_BYTES) {
                std::string unescaped;
                unescaped.reserve(val_str.size());
                for (size_t i = 0; i < val_str.size(); ++i) {
                    if (val_str[i] == '\\' && i + 1 < val_str.size()) {
                        char c = val_str[i + 1];
                        switch (c) {
                            case 'n':  unescaped += '\n'; break;
                            case 'r':  unescaped += '\r'; break;
                            case 't':  unescaped += '\t'; break;
                            case '\\': unescaped += '\\'; break;
                            case '"':  unescaped += '"'; break;
                            case '\'': unescaped += '\''; break;
                            default:   unescaped += '\\'; unescaped += c; break;
                        }
                        i++;
                    } else {
                        unescaped += val_str[i];
                    }
                }
                val_str = unescaped;
            }
        }

        if (val_str == "true")  val_str = "1";
        if (val_str == "false") val_str = "0";

        // Enum resolution
        bool needs_enum = (entry.type != FT_STRING && entry.type != FT_BYTES &&
                           entry.type != FT_REPEATED_STRING && entry.type != FT_REPEATED_BYTES);
        if (needs_enum &&
            (val_str.find("::") != std::string::npos ||
             val_str.find("CONST_") != std::string::npos))
        {
#if defined(RESOLVE_ENUM_AVAILABLE)
            val_str = resolve_enum(val_str);
#else
            size_t lc = val_str.rfind("::");
            if (lc != std::string::npos) val_str = val_str.substr(lc + 2);
            size_t lu = val_str.find_last_of('_');
            if (val_str.find("CONST_") != std::string::npos && lu != std::string::npos)
                val_str = val_str.substr(lu + 1);
#endif
        }

        try {
            if (!repeated) {
                // Scalar set
                switch (entry.type) {
                    case FT_INT32: case FT_SINT32: case FT_FIXED32: case FT_SFIXED32:
                        *static_cast<int32_t*>(field_ptr) =
                            val_str.find('-') != std::string::npos
                            ? (int32_t)std::stoll(val_str,nullptr,0)
                            : (int32_t)std::stoull(val_str,nullptr,0); break;
                    case FT_UINT32:
                        *static_cast<uint32_t*>(field_ptr) =
                            val_str.find('-') != std::string::npos
                            ? (uint32_t)std::stoll(val_str,nullptr,0)
                            : (uint32_t)std::stoull(val_str,nullptr,0); break;
                    case FT_INT64: case FT_SINT64: case FT_FIXED64: case FT_SFIXED64:
                        *static_cast<int64_t*>(field_ptr) =
                            val_str.find('-') != std::string::npos
                            ? (int64_t)std::stoll(val_str,nullptr,0)
                            : (int64_t)std::stoull(val_str,nullptr,0); break;
                    case FT_UINT64:
                        *static_cast<uint64_t*>(field_ptr) =
                            val_str.find('-') != std::string::npos
                            ? (uint64_t)std::stoll(val_str,nullptr,0)
                            : std::stoull(val_str,nullptr,0); break;
                    case FT_BOOL:
                        *static_cast<bool*>(field_ptr) = (val_str != "0"); break;
                    case FT_FLOAT:
                        *static_cast<float*>(field_ptr) = std::stof(val_str); break;
                    case FT_DOUBLE:
                        *static_cast<double*>(field_ptr) = std::stod(val_str); break;
                    case FT_STRING: case FT_BYTES:
                        *static_cast<std::string*>(field_ptr) = val_str; break;
                    default: break;
                }
            } else {
                // Repeated add
                switch (entry.type) {
                    case FT_REPEATED_STRING: case FT_REPEATED_BYTES:
                        static_cast<std::vector<std::string>*>(field_ptr)->push_back(val_str);
                        break;
                    case FT_INT32_PACKED: case FT_SINT32_PACKED:
                    case FT_FIXED32_PACKED: case FT_SFIXED32_PACKED:
                    case FT_UINT32_PACKED: case FT_FLOAT_PACKED: {
                        auto* vec = static_cast<std::vector<uint32_t>*>(field_ptr);
                        if (entry.type == FT_FLOAT_PACKED) {
                            float fval = std::stof(val_str);
                            uint32_t uval;
                            std::memcpy(&uval, &fval, 4);
                            vec->push_back(uval);
                        } else {
                            vec->push_back(val_str.find('-') != std::string::npos
                                ? (uint32_t)std::stoll(val_str,nullptr,0)
                                : (uint32_t)std::stoull(val_str,nullptr,0));
                        }
                        break;
                    }
                    case FT_INT64_PACKED: case FT_SINT64_PACKED:
                    case FT_FIXED64_PACKED: case FT_SFIXED64_PACKED:
                    case FT_UINT64_PACKED: case FT_DOUBLE_PACKED: {
                        auto* vec = static_cast<std::vector<uint64_t>*>(field_ptr);
                        if (entry.type == FT_DOUBLE_PACKED) {
                            double dval = std::stod(val_str);
                            uint64_t uval;
                            std::memcpy(&uval, &dval, 8);
                            vec->push_back(uval);
                        } else {
                            vec->push_back(val_str.find('-') != std::string::npos
                                ? (uint64_t)std::stoll(val_str,nullptr,0)
                                : (uint64_t)std::stoull(val_str,nullptr,0));
                        }
                        break;
                    }
                    case FT_BOOL_PACKED:
                        static_cast<std::vector<bool>*>(field_ptr)->push_back(val_str != "0");
                        break;
                    case FT_ENUM_PACKED: {
                        auto* vec = static_cast<std::vector<int32_t>*>(field_ptr);
                        vec->push_back(val_str.find('-') != std::string::npos
                            ? (int32_t)std::stoll(val_str,nullptr,0)
                            : (int32_t)std::stoull(val_str,nullptr,0));
                        break;
                    }
                    // FT_UINT32 in a sub_fields context (e.g. sequence_id) — scalar
                    case FT_UINT32:
                        *static_cast<uint32_t*>(field_ptr) =
                            (uint32_t)std::stoull(val_str,nullptr,0); break;
                    default: break;
                }
            }
        } catch (...) {
            std::cerr << "[Warning] coerce_and_apply: failed for val='"
                      << val_str << "' field='" << entry.name << "'\n";
        }
    }

    // -----------------------------------------------------------------------
    // set_value / add_value on global base_obj
    // -----------------------------------------------------------------------
    static void set_value(void* base_obj, const std::vector<FieldEntry>& table,
                          const std::string& fqn, const std::string& val_str)
    {
        const FieldEntry* e = find_entry(table, fqn);
        if (!e) return;
        void* fp = static_cast<uint8_t*>(base_obj) + e->offset;
        coerce_and_apply(fp, *e, val_str, false);
    }

    static void add_value(void* base_obj, const std::vector<FieldEntry>& table,
                          const std::string& fqn, const std::string& val_str)
    {
        const FieldEntry* e = find_entry(table, fqn);
        if (!e) return;
        void* fp = static_cast<uint8_t*>(base_obj) + e->offset;
        coerce_and_apply(fp, *e, val_str, true);
    }

    // -----------------------------------------------------------------------
    // set_value_in_sub: operate on an element of a FT_REPEATED_SUBMSG vector.
    // elem_ptr — pointer to the element (returned by add_element_fn).
    // -----------------------------------------------------------------------
    static void set_value_in_sub(void* elem_ptr,
                                 const std::vector<FieldEntry>& sub_fields,
                                 const std::string& field_name,
                                 const std::string& val_str)
    {
        const FieldEntry* se = find_in_sub(sub_fields, field_name);
        if (!se) return;
        void* fp = static_cast<uint8_t*>(elem_ptr) + se->offset;
        coerce_and_apply(fp, *se, val_str, false);
    }

    // add_value directly to a known field pointer (used for ->Add() path)
    static void add_value_to_ptr(void* field_ptr, const FieldEntry& entry,
                                 const std::string& val_str)
    {
        coerce_and_apply(field_ptr, entry, val_str, true);
    }
};
