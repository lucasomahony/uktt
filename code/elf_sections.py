# elf_sections.py
# Source: https://github.com/icyphox/asdf/tree/master/reversing-elf

from elftools.elf.elffile import ELFFile

with open('./test1_32', 'rb') as f:
    e = ELFFile(f)
    for section in e.iter_sections():
        print( hex( section['sh_addr']), section.name)
