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

static char *in_cstr(struct dsc$descriptor *s)
{
    int slen, ix;
    char *sptr, *res;
    if(s->dsc$b_class == DSC$K_CLASS_S || s->dsc$b_class == DSC$K_CLASS_D)
    {
        slen = s->dsc$w_length;
        sptr = s->dsc$a_pointer;
    }
    else if(s->dsc$b_class == DSC$K_CLASS_VS) 
    {
        slen = *((short int *)s->dsc$a_pointer);
        sptr = s->dsc$a_pointer + sizeof(short int);
    }
    else
    {
        fprintf(stderr, "Unsupported descriptor class: %d\n", s->dsc$b_class);
        exit(SS$_ABORT);
    }
    res = malloc(slen + 1);
    strncpy(res, sptr, slen);
    res[slen] = 0;
    /* trim traling whitespace */
    ix = slen - 1;
    while(ix >= 0 && (res[ix] == ' ' || res[ix] == 0))
    {
        res[ix] = 0;
        ix--;
    }
    return res;
}

static int out_maxlen(struct dsc$descriptor *s)
{
    if(s->dsc$b_class == DSC$K_CLASS_S || s->dsc$b_class == DSC$K_CLASS_VS)
    {
        return s->dsc$w_length;
    }
    else if(s->dsc$b_class == DSC$K_CLASS_D)
    {
        return 65535;
    }
    else
    {
        fprintf(stderr, "Unsupported descriptor class: %d\n", s->dsc$b_class);
        exit(SS$_ABORT);
    }
}

static void out_cstr(const char *cs, struct dsc$descriptor *s)
{
    int slen;
    char *sptr;
    slen = strlen(cs);
    if(s->dsc$b_class == DSC$K_CLASS_S)
    {
        sptr = s->dsc$a_pointer;
        if(slen > s->dsc$w_length) slen = s->dsc$w_length;
    }
    else if(s->dsc$b_class == DSC$K_CLASS_D)
    {
        str$get1_dx(&slen, s);
        sptr = s->dsc$a_pointer;
    }
    else if(s->dsc$b_class == DSC$K_CLASS_VS)
    {
        sptr = s->dsc$a_pointer + sizeof(short int);
        if(slen > s->dsc$w_length) slen = s->dsc$w_length;
        *((short int *)s->dsc$a_pointer) = slen;
    }
    else
    {
        fprintf(stderr, "Unsupported descriptor class: %d\n", s->dsc$b_class);
        exit(SS$_ABORT);
    }
    memcpy(sptr, cs, slen);
}

