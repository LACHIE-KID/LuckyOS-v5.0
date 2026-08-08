typedef void* (*IMP)(void*, void*, ...);

// Handles Objective-C class registration for bare-metal
void __objc_exec_class(void* module) {
    (void)module;
}

// Handles method dispatch lookup
IMP objc_msg_lookup(void* receiver, void* selector) {
    (void)receiver;
    (void)selector;
    return (IMP)0;
}

// Generic msgSend entry point
void objc_msgSend(void) {
}