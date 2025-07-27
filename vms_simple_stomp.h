#ifndef VMS_SIMPLE_STOMP_H
#define VMS_SIMPLE_STOMP_H

#ifdef VMS
#include <descrip.h>
#else
struct dsc$descriptor;
#endif

#include "simple_stomp.h"

void vms_simple_stomp_debug(int *debug);
int vms_simple_stomp_initx(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port, struct dsc$descriptor *client_id,
    struct dsc$descriptor *username, struct dsc$descriptor *password);
int vms_simple_stomp_init(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port, struct dsc$descriptor *client_id);
int vms_simple_stomp_write(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg);
int vms_simple_stomp_sub(simple_stomp_t *ctx, struct dsc$descriptor *qname);
int vms_simple_stomp_unsub(simple_stomp_t *ctx, struct dsc$descriptor *qname);
int vms_simple_stomp_readone(simple_stomp_t *ctx, struct dsc$descriptor *msg, int *msglen);
int vms_simple_stomp_read(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg, int *msglen);
int vms_simple_stomp_close(simple_stomp_t *ctx);

#endif
