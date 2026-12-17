"""MIT-0. Print key identities for three XKB layouts, for the browser check."""
from ctypes import CDLL, Structure, c_char_p, c_uint, c_void_p, byref, POINTER
import json

class Names(Structure):
    _fields_ = [(name, c_char_p) for name in ("rules", "model", "layout", "variant", "options")]

lib = CDLL("libxkbcommon.so.0")
def function(name, result, *args):
    fn = getattr(lib, "xkb_" + name)
    fn.restype = result
    fn.argtypes = args
    return fn

context = function("context_new", c_void_p, c_uint)(0)
make = function("keymap_new_from_names", c_void_p, c_void_p, POINTER(Names), c_uint)
keycode = function("keymap_key_by_name", c_uint, c_void_p, c_char_p)
state_new = function("state_new", c_void_p, c_void_p)
symbol = function("state_key_get_one_sym", c_uint, c_void_p, c_uint)
update = function("state_update_key", c_uint, c_void_p, c_uint, c_uint)
data = {}
for layout in ("us", "fr", "de"):
    keymap = make(context, byref(Names(None, b"pc105", layout.encode(), None, None)), 0)
    assert keymap
    state = state_new(keymap)
    code = lambda key: keycode(keymap, key)
    row = {key:chr(symbol(state, code(physical))) for key,physical in
           [("KeyQ",b"AD01"),("KeyY",b"AD06"),("Digit1",b"AE01")]}
    for shift in (False,True):
        update(state, code(b"LCTL"), 1)
        if shift:
            update(state, code(b"LFSH"), 1)
        assert symbol(state, code(b"RTRN")) == 0xff0d # XKB_KEY_Return
        row["stop" if shift else "run"] = dict(key="Enter",code="Enter",ctrlKey=True,shiftKey=shift)
    data[layout]=row
print(json.dumps(data, ensure_ascii=False, indent=2))
