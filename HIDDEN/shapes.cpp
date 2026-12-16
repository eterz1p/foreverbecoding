typedef enum {
    ShapeKind_Null,
    ShapeKind_Circle,
    ShapeKind_Rect,
} ShapeKind;

typedef struct {
    ShapeKind kind;
    float x, y;
    float w, h;       // radius stored in w for circles
    uint32_t gen;
    bool     alive;
} ShapeSlot;

#define SHAPE_POOL_SIZE 256
static ShapeSlot  shape_pool[SHAPE_POOL_SIZE];
static uint32_t   shape_freelist[SHAPE_POOL_SIZE];
static uint32_t   shape_freelist_count;

// pack index+gen into the opaque u64
static Shape_Handle shape_handle_make(uint32_t index, uint32_t gen) {
    Shape_Handle h;
    h.u64[0] = ((uint64_t)gen << 32) | index;
    return h;
}

static void shape_handle_unpack(Shape_Handle h, uint32_t *index, uint32_t *gen) {
    *index = (uint32_t)(h.u64[0] & 0xFFFFFFFF);
    *gen   = (uint32_t)(h.u64[0] >> 32);
}

static ShapeSlot* shape_slot_from_handle(Shape_Handle h) {
    uint32_t index, gen;
    shape_handle_unpack(h, &index, &gen);
    if (index == 0 || index >= SHAPE_POOL_SIZE) return NULL;
    ShapeSlot *slot = &shape_pool[index];
    if (!slot->alive || slot->gen != gen)       return NULL;  // stale handle
    return slot;
}

static Shape_Handle shape_alloc(ShapeKind kind, float x, float y, float w, float h) {
    assert(shape_freelist_count > 0 && "shape pool exhausted");
    uint32_t index = shape_freelist[--shape_freelist_count];
    ShapeSlot *slot = &shape_pool[index];
    slot->kind  = kind;
    slot->x = x; slot->y = y;
    slot->w = w; slot->h = h;
    slot->alive = true;
    // gen stays incremented from last free — already correct
    return shape_handle_make(index, slot->gen);
}

// --- public API impl ---

void shape_system_init(void) {
    // index 0 = null/reserved, start from 1
    for (uint32_t i = 1; i < SHAPE_POOL_SIZE; i++)
        shape_freelist[shape_freelist_count++] = i;
}

Shape_Handle shape_circle_open(float x, float y, float radius) {
    return shape_alloc(ShapeKind_Circle, x, y, radius, radius);
}

Shape_Handle shape_rect_open(float x, float y, float w, float h) {
    return shape_alloc(ShapeKind_Rect, x, y, w, h);
}

void shape_draw(Shape_Handle h) {
    ShapeSlot *slot = shape_slot_from_handle(h);
    if (!slot) return;  // silently handles null/stale — no crash
    switch (slot->kind) {
        case ShapeKind_Circle: printf("draw circle at (%.1f,%.1f) r=%.1f\n", slot->x, slot->y, slot->w); break;
        case ShapeKind_Rect:   printf("draw rect   at (%.1f,%.1f) w=%.1f h=%.1f\n", slot->x, slot->y, slot->w, slot->h); break;
        default: break;
    }
}

void shape_close(Shape_Handle h) {
    uint32_t index, gen;
    shape_handle_unpack(h, &index, &gen);
    ShapeSlot *slot = &shape_pool[index];
    if (!slot->alive || slot->gen != gen) return;  // double-free safe
    slot->alive = false;
    slot->gen++;                                    // invalidate all existing handles
    shape_freelist[shape_freelist_count++] = index;
}