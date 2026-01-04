# elf_relocations.py
# Source: https://github.com/icyphox/asdf/tree/master/reversing-elf

import sys
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

with open('./test1_32', 'rb') as f:
    e = ELFFile(f)
    for section in e.iter_sections():
        if isinstance(section, RelocationSection):
            print( f'{section.name}:')
            symbol_table = e.get_section( section['sh_link'])
            for relocation in section.iter_relocations():
                symbol = symbol_table.get_symbol( relocation['r_info_sym'])
                #addr = hex( relocation['r_offest'])   ##  - KeyError: 'r_offest'
                ##      ... /usr/local/lib/python3.8/site-packages/elftools/
                print( f'{symbol.name}')
