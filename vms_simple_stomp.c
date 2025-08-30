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

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <ssdef.h>
#include <descrip.h>
#include <str$routines.h>

#include "vms_simple_stomp.h"

static void print(char *msg)
{
   printf("%s\n", msg);
}

#include "cstr.c"

void vms_simple_stomp_debug(int *debug)
{
    simple_stomp_debug(*debug);
}

int vms_simple_stomp_init(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port)
{
    int stat;
    char *host2;
    host2 = in_cstr(host);
    stat = simple_stomp_init(ctx, host2, *port, print);
    free(host2);
    return stat;
}

int vms_simple_stomp_initx(simple_stomp_t *ctx, struct dsc$descriptor *host, int *port,
                           struct dsc$descriptor *clientid, struct dsc$descriptor *un, struct dsc$descriptor *pw)
{
    int stat;
    char *host2, *clientid2, *un2, *pw2;
    host2 = in_cstr(host);
    clientid2 = in_cstr(clientid);
    un2 = in_cstr(un);
    pw2 = in_cstr(pw);
    stat = simple_stomp_initx(ctx, host2, *port, clientid2, un2, pw2, print);
    free(host2);
    free(clientid2);
    free(un2);
    free(pw2);
    return stat;
}

int vms_simple_stomp_write(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg)
{
    int stat;
    char *qname2, *msg2;
    qname2 = in_cstr(qname);
    msg2 = in_cstr(msg);
    stat = simple_stomp_write(ctx, qname2, msg2);
    free(qname2);
    free(msg2);
    return stat;
}

int vms_simple_stomp_sub(simple_stomp_t *ctx, struct dsc$descriptor *qname)
{
    int stat;
    char *qname2;
    qname2 = in_cstr(qname);
    stat = simple_stomp_sub(ctx, qname2);
    free(qname2);
    return stat;
}

int vms_simple_stomp_unsub(simple_stomp_t *ctx, struct dsc$descriptor *qname)
{
    int stat;
    char *qname2;
    qname2 = in_cstr(qname);
    stat = simple_stomp_unsub(ctx, qname2);
    free(qname2);
    return stat;
}

int vms_simple_stomp_readone(simple_stomp_t *ctx, struct dsc$descriptor *msg, int *msglen)
{
    int stat, len;
    char *temp;
    len = out_maxlen(msg);
    temp = malloc(len + 1);
    stat = simple_stomp_readone(ctx, temp);
    out_cstr(temp, msg);
    if(msglen != NULL) *msglen = strlen(temp);
    free(temp);
    return stat;
}

int vms_simple_stomp_readone0(simple_stomp_t *ctx, struct dsc$descriptor *msg)
{
    return vms_simple_stomp_readone(ctx, msg, NULL);
}

int vms_simple_stomp_read(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg, int *msglen)
{
    int stat, len;
    char *qname2, *temp;
    len = out_maxlen(msg);
    qname2 = in_cstr(qname);
    temp = malloc(len + 1);
    stat = simple_stomp_read(ctx, qname2, temp);
    out_cstr(temp, msg);
    if(msglen != NULL) *msglen = strlen(temp);
    free(qname2);
    free(temp);
    return stat;
}

int vms_simple_stomp_read0(simple_stomp_t *ctx, struct dsc$descriptor *qname, struct dsc$descriptor *msg)
{
    return vms_simple_stomp_read(ctx, qname, msg, NULL);
}

int vms_simple_stomp_close(simple_stomp_t *ctx)
{
    return simple_stomp_close(ctx);
}

