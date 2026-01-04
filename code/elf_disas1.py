# elf_disas1.py
# Source: https://github.com/icyphox/asdf/tree/master/reversing-elf

from elftools.elf.elffile import ELFFile
from capstone import *

with open('./test1_32', 'rb') as f:
    elf = ELFFile(f)
    code = elf.get_section_by_name('.text')
    ops = code.data()
    addr = code['sh_addr']
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    for i in md.disasm(ops, addr):
        print( f'0x{i.address:x}:\t{i.mnemonic}\t{i.op_str}')
