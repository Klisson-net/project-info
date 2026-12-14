"""Runs a WASI command module with Wasmtime, as `wasmtime run program.wasm` does:
no arguments but the program name, no environment, standard streams inherited."""
import sys
from wasmtime import Engine, Linker, Module, Store, WasiConfig, ExitTrap

engine = Engine()
module = Module.from_file(engine, sys.argv[1])
linker = Linker(engine)
linker.define_wasi()
store = Store(engine)
config = WasiConfig()
config.argv = [sys.argv[1].rsplit("/", 1)[-1]]
config.inherit_stdout()
config.inherit_stderr()
store.set_wasi(config)
instance = linker.instantiate(store, module)
try:
    instance.exports(store)["_start"](store)
    sys.exit(0)
except ExitTrap as e:
    sys.exit(e.code)
