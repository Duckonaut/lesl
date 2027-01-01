#include "lesl/sdl.hpp"
#include "gtest/gtest.h"

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL.h>

#include <lesl/lesl.hpp>

#include "compilation_utils.hpp"

TEST(Compilation, White) {
    static const char* white_shader = "struct VsIn { float4 p }"
                                      "struct FsOut { float4 c }"
                                      "function vertex (VsIn v) -> () {"
                                      "    POSITION = v.p"
                                      "}"
                                      "function fragment () -> (FsOut o) {"
                                      "    o.c = float4(1.0, 1.0, 1.0, 1.0)"
                                      "}"
                                      "pipeline White {"
                                      "    Vertex = vertex,"
                                      "    Fragment = fragment,"
                                      "}";

    lesl::CompilationResult cr = lesl::compile(
        white_shader,
        "White",
        lesl::sdl::SDL3BindingManager{
            lesl::sdl::SDL3BindingManager::BindingAllocationMode::SingleInputMultipleUniform }
    );

    ASSERT_TRUE(cr.is_ok());

    ASSERT_TRUE(spv_validate(cr.compiled_program.data(), cr.compiled_program.size()));
}

TEST(Compilation, MatrixAddSubValid) {
    static const char* test_shader = "struct VsIn { float4 p }"
                                      "struct FsOut { float4 c }"
                                      "struct Uniforms { float4x4 a, float4x4 b }"
                                      "function vertex (VsIn v, Uniforms u) -> () {"
                                      "    POSITION = (u.a + u.b) * v.p"
                                      "}"
                                      "function fragment () -> (FsOut o) {"
                                      "    o.c = float4(1.0, 1.0, 1.0, 1.0)"
                                      "}"
                                      "pipeline Test {"
                                      "    Vertex = vertex,"
                                      "    Fragment = fragment,"
                                      "}";
    lesl::CompilationResult cr = lesl::compile(
        test_shader,
        "Test",
        lesl::sdl::SDL3BindingManager{
            lesl::sdl::SDL3BindingManager::BindingAllocationMode::SingleInputMultipleUniform }
    );

    ASSERT_TRUE(cr.is_ok());

    ASSERT_TRUE(spv_validate(cr.compiled_program.data(), cr.compiled_program.size()));
}

TEST(Compilation, MatrixAddSubBadSize) {
    static const char* test_shader = "struct VsIn { float4 p }"
                                      "struct FsOut { float4 c }"
                                      "struct Uniforms { float4x3 a, float4x4 b }"
                                      "function vertex (VsIn v, Uniforms u) -> () {"
                                      "    POSITION = (u.a + u.b) * v.p"
                                      "}"
                                      "function fragment () -> (FsOut o) {"
                                      "    o.c = float4(1.0, 1.0, 1.0, 1.0)"
                                      "}"
                                      "pipeline Test {"
                                      "    Vertex = vertex,"
                                      "    Fragment = fragment,"
                                      "}";
    lesl::CompilationResult cr = lesl::compile(
        test_shader,
        "Test",
        lesl::sdl::SDL3BindingManager{
            lesl::sdl::SDL3BindingManager::BindingAllocationMode::SingleInputMultipleUniform }
    );

    ASSERT_TRUE(!cr.is_ok());

    ASSERT_TRUE(has_error(cr, lesl::ErrorType::IncompatibleTypes));
}
