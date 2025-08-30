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

module common(input, output);

[external('decc$free')]
procedure free_c_str(ptr : c_str_t); external;

type
   pstr = varying [32000] of char;
   word = [word] 0..32767;
   byte = [byte] -128..127;

function fix(s : pstr) : pstr;

begin
   fix := substr(s, 1, s.length);
end;

function int2str(v : integer) : pstr;

var
   res : pstr;

begin
   writev(res, v:1);
   int2str := res;
end;

end.
