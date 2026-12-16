typedef struct {
    uint64_t u64[1];   // opaque — one slot for the backend to use however it wants
} Shape_Handle;

// null handle helper
static inline Shape_Handle shape_handle_zero(void) {
    return (Shape_Handle){0};
}
static inline bool shape_handle_is_null(Shape_Handle h) {
    return h.u64[0] == 0;
}

// public API
Shape_Handle shape_circle_open(float x, float y, float radius);
Shape_Handle shape_rect_open  (float x, float y, float w, float h);
void         shape_draw       (Shape_Handle h);
void         shape_close      (Shape_Handle h);