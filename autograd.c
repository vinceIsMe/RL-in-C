#include <stdint.h>
#include "base.h"
#include "arena.h"
#include "arena.c"
#define Num_OF_INPUTS 2

typedef struct Var Var;
typedef uint32_t u32;
typedef float f32;

typedef struct VarType VarType; ;
typedef struct matrix matrix;
typedef struct model_state model_state;

typedef b32 varShapeFunc(Var* a, Var* b , u32 cols, u32 rows);
typedef void varFunc(Var* a);
typedef enum FLAGS FLAGS ;
struct matrix {
    u32 rows;
    u32 cols;
    //32-bit unsigned
    f32* data;
    //float 32
};
enum FLAGS {
    VAR_FLAG_NONE = 0,
    //VAR 0 == 0
    VAR_FLAG_REQUIRES_GRAD = (1 << 0),
    //VAR 1 == 1 0001
    VAR_FLAG_IS_PARAMETER  = (1 << 1)
    //VAR_FLAG_IS_PARAMETER 1 << 1 0010
};
struct Var{
    u32 index;
    u32 flags;
    VarType* type;
    matrix* val;
    matrix* grad;

    Var* input[Num_OF_INPUTS];
};
struct VarType{
    const char* name;
    u32 num_inputs;
    varShapeFunc* shape;
    varFunc* forward;
    varFunc* backward;
};
struct model_state{
    u32 num_vars;
    f32 advantage;
};
matrix* create_matrix(mem_arena* arena, u32 rows, u32 cols) {
    matrix* out = PUSH_STRUCT(arena, matrix);

    out->rows = rows;
    out->cols = cols;
    out->data = malloc(sizeof(f32) * rows * cols);

    return out;
}
Var* create_var(mem_arena* arena, model_state* model, u32 rows, u32 cols , u32 flags){
    Var* out = PUSH_STRUCT(arena, Var);
    out->flags = flags;
    out->index = model->num_vars++; 
    out->type = NULL;

    matrix* val = create_matrix(arena, rows, cols);

    out->val = val;

    if (flags & VAR_FLAG_REQUIRES_GRAD) {
        matrix* grad = create_matrix(arena, rows, cols);
        out->grad = grad;
    } else {
        out->grad = NULL;
    }
    return out;
}
struct Graph {
    Var** vars;
    // 指向指標的指標
    u32 size;
};
Var *create_node(model_state* model,Var *a ,Var *b){}
Var* var_softmax(mem_arena* arena, model_state* model,Var* input){}
Var* var_relu(mem_arena* arena, model_state* mdoel,Var* input){}
Var* var_add(mem_arena* arena, model_state* model,Var* a ,Var* b){}
Var* var_sub(mem_arena* arena, model_state* model,Var* a ,Var* b){}
Var* var_matmul(mem_arena* arena, model_state* model,Var* input){}
Var* var_reinforce(mem_arena* arena, model_state* model,VarType type,Var *probs ,Var *rewards){}

void var_softmax_foward(mem_arena* arena, model_state* model,Var* input){};
void var_relu_foward(mem_arena* arena, model_state* model,Var* input){};
void var_add_foward(mem_arena* arena, model_state* model,Var* a ,Var* b){};
void var_sub_foward(mem_arena* arena, model_state* model,Var* a ,Var* b){};
void var_matmul_foward(mem_arena* arena, model_state* model,Var* input){};
void var_reinforce_foward(mem_arena* arena, model_state* model,Var* peobs ,Var *rewards){};

void var_softmax_backward(Var *var){};
void var_relu_backward(Var *var){};
void var_add_backward(Var *var){};
void var_sub_backward(Var *var){};
void var_mathmul_backward(Var *var){};
void var_reinforce_backward(Var *var){};




int main(void) {
    mem_arena* arena = arena_create(1000);
    model_state model = {0};

    Var* a = create_var(
        arena, &model, 2, 2,
        VAR_FLAG_REQUIRES_GRAD
    );

    printf("Index: %u\n", a->index);
    printf("Rows: %u\n", a->val->rows);
    printf("Cols: %u\n", a->val->cols);
    printf("Flags: %u\n", a->flags);
    printf("Grad: %p\n", (void*)a->grad);
    printf("Num Vars: %u\n", model.num_vars);

    return 0;
}