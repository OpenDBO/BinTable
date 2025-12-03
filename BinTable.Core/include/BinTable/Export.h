/**
 * @file Export.h
 * @brief DLL 导出宏定义
 */

#pragma once

#ifdef _WIN32
    #ifdef BINTABLE_EXPORTS
        #define BINTABLE_API __declspec(dllexport)
    #else
        #define BINTABLE_API __declspec(dllimport)
    #endif
    #define BINTABLE_CALL __cdecl
#else
    #define BINTABLE_API __attribute__((visibility("default")))
    #define BINTABLE_CALL
#endif

// C API 导出
#ifdef __cplusplus
    #define BINTABLE_EXTERN_C extern "C"
#else
    #define BINTABLE_EXTERN_C
#endif

#define BINTABLE_EXPORT BINTABLE_EXTERN_C BINTABLE_API
