#pragma once

#include "spirv-tools/libspirv.hpp"
#include <lesl/lesl.hpp>
#include <algorithm>

inline void CLIMessageConsumer(
    spv_message_level_t level,
    const char*,
    const spv_position_t& position,
    const char* message
) {
    switch (level) {
        case SPV_MSG_FATAL:
        case SPV_MSG_INTERNAL_ERROR:
        case SPV_MSG_ERROR:
            std::cerr << "error: line " << position.index << ": " << message << std::endl;
            break;
        case SPV_MSG_WARNING:
            std::cout << "warning: line " << position.index << ": " << message << std::endl;
            break;
        case SPV_MSG_INFO:
            std::cout << "info: line " << position.index << ": " << message << std::endl;
            break;
        default:
            break;
    }
}

inline bool spv_validate(const void* code, size_t size) {
    spvtools::SpirvTools tools(spv_target_env::SPV_ENV_VULKAN_1_1);

    bool result = tools.Validate((const uint32_t*)code, size / 4);

    if (!result) {
        tools.SetMessageConsumer(CLIMessageConsumer);
    }

    return result;
}

inline bool has_error(const lesl::CompilationResult& cr, lesl::ErrorType error_type) {
    return !cr.is_ok() &&
           std::any_of(cr.errors.begin(), cr.errors.end(), [error_type](lesl::Error e) {
               return e.type == error_type;
           });
}
