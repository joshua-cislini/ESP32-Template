/**
 * @file greeting.h
 * @brief Portable example module; replace it with your own application code.
 */
#ifndef GREETING_H
#define GREETING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Writes "Hello, <name>!" into @p buffer without allocating memory.
 *
 * @param buffer Destination buffer (null-terminated when @p size > 0).
 * @param size Size of @p buffer in bytes.
 * @param name Name to greet; NULL or "" selects "World".
 * @return The full greeting length, like snprintf. A value greater than or
 *         equal to @p size indicates truncation; -1 indicates a NULL buffer.
 */
int greeting_format(char *buffer, size_t size, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* GREETING_H */
