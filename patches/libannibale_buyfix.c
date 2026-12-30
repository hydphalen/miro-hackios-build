#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

extern void *dlsym(void *handle, const char *symbol);
extern void *dlopen(const char *path, int mode);

#define RTLD_DEFAULT ((void *)-2)
#define RTLD_LAZY 1
#define RTLD_GLOBAL 8

typedef void *id;
typedef void *Class;
typedef void *SEL;
typedef void *Method;
typedef void *IMP;

static Class (*p_objc_getClass)(const char *);
static SEL (*p_sel_registerName)(const char *);
static Method (*p_class_getInstanceMethod)(Class, SEL);
static IMP (*p_method_setImplementation)(Method, IMP);
static void *p_objc_msgSend;

static IMP orig_encode_req;

static id ns_str(const char *s) {
    Class cls = p_objc_getClass("NSString");
    if (!cls || !s) return 0;
    return ((id (*)(id, SEL, const char *))p_objc_msgSend)(
        cls, p_sel_registerName("stringWithUTF8String:"), s);
}

/*
 * On SEP-less HackiOS devices, iOS cannot present the Payment Sheet confirmation
 * for first-time free App Store acquisitions (MZCommerce.ConfirmPaymentSheet_message).
 * Strictly when purchaseInfo.isFree == YES (paid purchases are never modified),
 * mark the free acquisition as confirmed before AMSMescal signs the request.
 */
static id hook_encode_req(id self, SEL sel) {
    id (*msg_id)(id, SEL) = (id (*)(id, SEL))p_objc_msgSend;
    bool (*msg_bool)(id, SEL) = (bool (*)(id, SEL))p_objc_msgSend;
    bool (*msg_resp)(id, SEL, SEL) = (bool (*)(id, SEL, SEL))p_objc_msgSend;
    void (*msg_set_bool)(id, SEL, bool) = (void (*)(id, SEL, bool))p_objc_msgSend;
    void (*msg_set_kv)(id, SEL, id, id) = (void (*)(id, SEL, id, id))p_objc_msgSend;

    if (self && msg_resp(self, p_sel_registerName("respondsToSelector:"), p_sel_registerName("purchaseInfo"))) {
        id info = msg_id(self, p_sel_registerName("purchaseInfo"));
        if (info && msg_resp(info, p_sel_registerName("respondsToSelector:"), p_sel_registerName("isFree"))) {
            if (msg_bool(info, p_sel_registerName("isFree"))) {
                if (msg_resp(info, p_sel_registerName("respondsToSelector:"), p_sel_registerName("setHasBeenAuthedForBuy:"))) {
                    msg_set_bool(info, p_sel_registerName("setHasBeenAuthedForBuy:"), true);
                }
                if (msg_resp(info, p_sel_registerName("respondsToSelector:"), p_sel_registerName("buyParams"))) {
                    id bp = msg_id(info, p_sel_registerName("buyParams"));
                    if (bp) {
                        SEL setParam = p_sel_registerName("setParameter:forKey:");
                        SEL setProp  = p_sel_registerName("setProperty:forKey:");
                        SEL useSel = msg_resp(bp, p_sel_registerName("respondsToSelector:"), setParam) ? setParam :
                                     (msg_resp(bp, p_sel_registerName("respondsToSelector:"), setProp) ? setProp : 0);
                        if (useSel) {
                            id t = ns_str("true");
                            msg_set_kv(bp, useSel, t, ns_str("hasConfirmedPaymentSheet"));
                            msg_set_kv(bp, useSel, t, ns_str("hasBeenAuthedForBuy"));
                            msg_set_kv(bp, useSel, t, ns_str("hasConfirmedDownload"));
                        }
                    }
                }
            }
        }
    }
    return ((id (*)(id, SEL))orig_encode_req)(self, sel);
}

__attribute__((constructor))
static void buyfix_init(void) {
    p_objc_getClass = dlsym(RTLD_DEFAULT, "objc_getClass");
    p_sel_registerName = dlsym(RTLD_DEFAULT, "sel_registerName");
    p_class_getInstanceMethod = dlsym(RTLD_DEFAULT, "class_getInstanceMethod");
    p_method_setImplementation = dlsym(RTLD_DEFAULT, "method_setImplementation");
    p_objc_msgSend = dlsym(RTLD_DEFAULT, "objc_msgSend");
    if (!p_objc_getClass || !p_sel_registerName || !p_class_getInstanceMethod || !p_method_setImplementation || !p_objc_msgSend) return;

    dlopen("/System/Library/PrivateFrameworks/AppleMediaServices.framework/AppleMediaServices", RTLD_LAZY | RTLD_GLOBAL);
    Class enc = p_objc_getClass("AMSPurchaseRequestEncoder");
    if (enc) {
        Method m = p_class_getInstanceMethod(enc, p_sel_registerName("encodeRequest"));
        if (m) {
            orig_encode_req = p_method_setImplementation(m, (IMP)hook_encode_req);
        }
    }
}
