#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import random
import sys

# -----------------------------------------------------------------------------
# Configuration
# -----------------------------------------------------------------------------
PACKAGE_NAME = "microbench"
MAX_NESTING_DEPTH = 3      # Maximum depth of nested messages
MAX_FIELDS_PER_MSG = 5    # Max fields in a single message
PROB_NESTED_MSG = 0.5      # Probability of creating a nested message definition
PROB_REPEATED = 0        # Probability of a field being 'repeated'
PROB_ENUM = 0            # Probability of creating an Enum

# Basic types supported by Protobuf
"""
BASIC_TYPES = [
    "int32", "int64", "uint32", "uint64", "sint32", "sint64",
    "fixed32", "fixed64", "sfixed32", "sfixed64",
    "bool", "float", "double", "string", "bytes"
]
"""
BASIC_TYPES = [
    "int32", "int64", "uint32", "uint64", "string", "bytes",
]


class ProtoGenerator:
    def __init__(self):
        self.msg_counter = 1
        self.indent_step = "  "

    def get_unique_msg_name(self):
        """Generates a globally unique message name (e.g., M1, M2...)."""
        name = f"M{self.msg_counter}"
        self.msg_counter += 1
        return name

    def generate_enum(self, indent_level):
        """Generates a random Enum definition with a reused name (e.g., E1)."""
        indent = self.indent_step * indent_level
        lines = []
        # We reuse 'E1' to test name collision handling in the parser
        enum_name = "E1" 
        lines.append(f"{indent}enum {enum_name} {{")
        
        # Generate random enum values
        num_values = random.randint(3, 5)
        for i in range(num_values):
            val_name = f"{enum_name}_CONST_{i+1}"
            val_num = random.randint(0, 100)
            lines.append(f"{indent}  {val_name} = {val_num};")
        
        lines.append(f"{indent}}}")
        return lines, enum_name

    def generate_message(self, depth=0):
        """
        Recursively generates a message definition.
        Returns: (List of strings containing the message code, Message Name)
        """
        indent = self.indent_step * depth
        msg_name = self.get_unique_msg_name()
        
        lines = []
        lines.append(f"{indent}message {msg_name} {{")
        
        # Determine number of fields for this message
        num_fields = random.randint(1, MAX_FIELDS_PER_MSG)
        field_id = 1
        
        for _ in range(num_fields):
            # 1. Randomly decide to define a Nested Message here
            if depth < MAX_NESTING_DEPTH and random.random() < PROB_NESTED_MSG:
                # Recursive call to create a nested message definition
                nested_lines, nested_name = self.generate_message(depth + 1)
                lines.extend(nested_lines)
                
                # Add a field that uses this new nested message
                qualifier = "repeated" if random.random() < PROB_REPEATED else "optional"
                lines.append(f"{indent}  {qualifier} {nested_name} f{field_id} = {field_id};")
                field_id += 1
                continue

            # 2. Randomly decide to define an Enum here
            if random.random() < PROB_ENUM:
                enum_lines, enum_name = self.generate_enum(depth + 1)
                lines.extend(enum_lines)
                
                qualifier = "optional" # Enums are usually optional or required
                lines.append(f"{indent}  {qualifier} {enum_name} f{field_id} = {field_id};")
                field_id += 1
                continue

            # 3. Standard Field Generation
            field_type = random.choice(BASIC_TYPES)
            qualifier = "repeated" if random.random() < PROB_REPEATED else "optional"
            
            lines.append(f"{indent}  {qualifier} {field_type} f{field_id} = {field_id};")
            field_id += 1

        lines.append(f"{indent}}}")
        return lines, msg_name

    def generate_file(self, num_root_msgs=5):
        """Generates the full content of the .proto file."""
        lines = []
        # Header
        lines.append('syntax = "proto2";')
        lines.append(f'package {PACKAGE_NAME};\n')
        
        # Generate Root Messages
        for _ in range(num_root_msgs):
            msg_lines, _ = self.generate_message(depth=0)
            lines.extend(msg_lines)
            lines.append("") # Empty line between messages
            
        return "\n".join(lines)

if __name__ == "__main__":
    # Settings
    output_file = "benchmark.proto"
    num_root_messages = 1 # Number of top-level messages to generate
    
    if len(sys.argv) > 1:
        output_file = sys.argv[1]

    generator = ProtoGenerator()
    content = generator.generate_file(num_root_msgs=num_root_messages)
    
    with open(output_file, "w") as f:
        f.write(content)
        
    print(f"Successfully generated '{output_file}'")
    print(f"- Syntax: proto2")
    print(f"- Package: {PACKAGE_NAME}")
    print(f"- Features: Deep Nesting, Repeated Fields, Duplicate Enums, Random Types")
