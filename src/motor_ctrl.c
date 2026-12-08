#include "motor_ctrl/motor_ctrl.h"

static size_t motor_ctrl_next(const motor_ctrl_t *rb, size_t index)
{
    size_t next = index + 1U;
    return (next == rb->capacity) ? 0U : next;
}

motor_ctrl_status_t motor_ctrl_init(motor_ctrl_t *rb, uint8_t *storage, size_t capacity)
{
    if ((rb == NULL) || (storage == NULL)) {
        return MOTOR_CTRL_ERR_NULL;
    }
    if (capacity == 0U) {
        return MOTOR_CTRL_ERR_SIZE;
    }
    rb->storage = storage;
    rb->capacity = capacity;
    motor_ctrl_reset(rb);
    return MOTOR_CTRL_OK;
}

motor_ctrl_status_t motor_ctrl_push(motor_ctrl_t *rb, uint8_t value)
{
    if (rb == NULL) {
        return MOTOR_CTRL_ERR_NULL;
    }
    if (rb->count == rb->capacity) {
        return MOTOR_CTRL_ERR_FULL;
    }
    rb->storage[rb->head] = value;
    rb->head = motor_ctrl_next(rb, rb->head);
    rb->count++;
    return MOTOR_CTRL_OK;
}

motor_ctrl_status_t motor_ctrl_pop(motor_ctrl_t *rb, uint8_t *out)
{
    motor_ctrl_status_t status = motor_ctrl_peek(rb, out);
    if (status == MOTOR_CTRL_OK) {
        rb->tail = motor_ctrl_next(rb, rb->tail);
        rb->count--;
    }
    return status;
}

motor_ctrl_status_t motor_ctrl_peek(const motor_ctrl_t *rb, uint8_t *out)
{
    if ((rb == NULL) || (out == NULL)) {
        return MOTOR_CTRL_ERR_NULL;
    }
    if (rb->count == 0U) {
        return MOTOR_CTRL_ERR_EMPTY;
    }
    *out = rb->storage[rb->tail];
    return MOTOR_CTRL_OK;
}

void motor_ctrl_reset(motor_ctrl_t *rb)
{
    if (rb != NULL) {
        rb->head = 0U;
        rb->tail = 0U;
        rb->count = 0U;
    }
}

size_t motor_ctrl_count(const motor_ctrl_t *rb)
{
    return (rb == NULL) ? 0U : rb->count;
}

bool motor_ctrl_is_empty(const motor_ctrl_t *rb)
{
    return motor_ctrl_count(rb) == 0U;
}

bool motor_ctrl_is_full(const motor_ctrl_t *rb)
{
    return (rb != NULL) && (rb->count == rb->capacity);
}
