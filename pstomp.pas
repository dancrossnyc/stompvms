(*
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
 *)

[inherit('common')]
module pstomp;

type
   stomp_ctx = array [1..2503] of integer;

[external('VMS_SIMPLE_STOMP_DEBUG')]
procedure stomp_debug(%REF debug : integer); extern;

[external('VMS_SIMPLE_STOMP_INIT')]
function stomp_init(%REF ctx : stomp_ctx;
                    %STDESCR host : packed array [l1..u1:integer] of char;
                    %REF port : integer) : integer; extern;

[external('VMS_SIMPLE_STOMP_INITX')]
function stomp_initx(%REF ctx : stomp_ctx;
                     %STDESCR host : packed array [l1..u1:integer] of char;
                     %REF port : integer;
                     %STDESCR clientid : packed array [l2..u2:integer] of char;
                     %STDESCR un : packed array [l3..u3:integer] of char;
                     %STDESCR pw : packed array [l4..u4:integer] of char) : integer; extern;

[external('VMS_SIMPLE_STOMP_WRITE')]
function stomp_write(%REF ctx : stomp_ctx;
                     %STDESCR qname : packed array [l1..u1:integer] of char;
                     %STDESCR msg : packed array [l2..u2:integer] of char) : integer; extern;

[external('VMS_SIMPLE_STOMP_SUB')]
function stomp_sub(%REF ctx : stomp_ctx;
                   %STDESCR qname : packed array [l1..u1:integer] of char) : integer; extern;

[external('VMS_SIMPLE_STOMP_UNSUB')]
function stomp_unsub(%REF ctx : stomp_ctx;
                     %STDESCR qname : packed array [l1..u1:integer] of char) : integer; extern;

[external('VMS_SIMPLE_STOMP_READONE')]
function stomp_readone(%REF ctx : stomp_ctx;
                       %STDESCR msg : packed array [l2..u2:integer] of char;
                       %REF msglen : integer) : integer; extern;

[external('VMS_SIMPLE_STOMP_READ')]
function stomp_read(%REF ctx : stomp_ctx;
                    %STDESCR qname : packed array [l1..u1:integer] of char;
                    %STDESCR msg : packed array [l2..u2:integer] of char;
                    %REF msglen : integer) : integer; extern;

[external('VMS_SIMPLE_STOMP_READONE0')]
function stomp_vreadone(%REF ctx : stomp_ctx;
                        %DESCR msg : pstr) : integer; extern;

[external('VMS_SIMPLE_STOMP_READ0')]
function stomp_vread(%REF ctx : stomp_ctx;
                     %STDESCR qname : packed array [l1..u1:integer] of char;
                     %DESCR msg : pstr) : integer; extern;

[external('VMS_SIMPLE_STOMP_CLOSE')]
function stomp_close(%REF ctx : stomp_ctx) : integer; extern;

end.
