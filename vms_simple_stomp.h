/*
 * Copyright 2025 Arne Vajhøj.
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License. 
 */

#ifndef VMS_SIMPLE_STOMP_H
#define VMS_SIMPLE_STOMP_H

#include <descrip.h>

#include "simple_stomp.h"

void vms_simple_stomp_debug(int *debug);
int vms_simple_stomp_init(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port);
int vms_simple_stomp_initx(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port,
                           struct dsc$descriptor *clientid, struct dsc$descriptor *un, struct dsc$descriptor *pw);
int vms_simple_stomp_write(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg);
int vms_simple_stomp_sub(simple_stomp_t *ctx, struct dsc$descriptor *qname);
int vms_simple_stomp_unsub(simple_stomp_t *ctx, struct dsc$descriptor *qname);
int vms_simple_stomp_readone(simple_stomp_t *ctx, struct dsc$descriptor *msg, int *msglen);
int vms_simple_stomp_readone0(simple_stomp_t *ctx, struct dsc$descriptor *msg);
int vms_simple_stomp_read(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg, int *msglen);
int vms_simple_stomp_read0(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg);
int vms_simple_stomp_close(simple_stomp_t *ctx);

#endif
