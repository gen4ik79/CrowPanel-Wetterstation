import re
from pathlib import Path
from typing import TYPE_CHECKING, Any

if TYPE_CHECKING:
    def Import(*args: str) -> None: ...
    env: Any

Import("env")


def generate_disasm(source, target, env):
    elf_path = Path(str(target[0]))
    out_path = elf_path.with_suffix(".disasm")

    cc_path = Path(env.subst("${CC}"))
    objdump_name = re.sub(r"(gcc|clang)(?=\.exe$|$)", "objdump", cc_path.name)
    objdump = cc_path.with_name(objdump_name)

    env.Execute(f'"{objdump}" -S  -C "{elf_path}" > "{out_path}"')


env.AddPostAction("$BUILD_DIR/${PROGNAME}.elf", generate_disasm)