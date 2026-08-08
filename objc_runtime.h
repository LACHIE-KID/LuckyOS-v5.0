#ifndef OBJC_RUNTIME_H
#define OBJC_RUNTIME_H

typedef struct ClassStruct* Class;
typedef struct ObjectStruct {
    Class isa;
} Object;

typedef struct ClassStruct {
    const char* name;
    void (*printWelcome)(Object* self);
} ClassStruct;

void objc_msgSend_welcome(Object* obj);

#endif