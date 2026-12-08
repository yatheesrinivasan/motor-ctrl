/**
 * @file motor_ctrl.h
 * @brief Fixed-capacity byte ring buffer (FIFO) with caller-provided storage.
 *
 * Sample component of the Golden Path template. Embedded-friendly by design:
 * no dynamic memory, no global state, explicit status codes, C11.
 * Replace it with your own component; keep the structure.
 */
#ifndef MOTOR_CTRL_H
#define MOTOR_CTRL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MOTOR_CTRL_OK = 0,
    MOTOR_CTRL_ERR_NULL,  /**< a required pointer argument was NULL */
    MOTOR_CTRL_ERR_SIZE,  /**< capacity of zero */
    MOTOR_CTRL_ERR_FULL,  /**< push on a full buffer; data unchanged */
    MOTOR_CTRL_ERR_EMPTY  /**< pop/peek on an empty buffer */
} motor_ctrl_status_t;

typedef struct {
    uint8_t *storage;
    size_t capacity;
    size_t head;  /**< index of the next write */
    size_t tail;  /**< index of the next read */
    size_t count; /**< number of stored bytes */
} motor_ctrl_t;

/** Initialise @p rb over @p storage of @p capacity bytes. */
motor_ctrl_status_t motor_ctrl_init(motor_ctrl_t *rb, uint8_t *storage, size_t capacity);

/** Append one byte. Returns MOTOR_CTRL_ERR_FULL (no overwrite) when full. */
motor_ctrl_status_t motor_ctrl_push(motor_ctrl_t *rb, uint8_t value);

/** Remove the oldest byte into @p out. */
motor_ctrl_status_t motor_ctrl_pop(motor_ctrl_t *rb, uint8_t *out);

/** Read the oldest byte into @p out without removing it. */
motor_ctrl_status_t motor_ctrl_peek(const motor_ctrl_t *rb, uint8_t *out);

/** Discard all content. */
void motor_ctrl_reset(motor_ctrl_t *rb);

size_t motor_ctrl_count(const motor_ctrl_t *rb);
bool motor_ctrl_is_empty(const motor_ctrl_t *rb);
bool motor_ctrl_is_full(const motor_ctrl_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_CTRL_H */
