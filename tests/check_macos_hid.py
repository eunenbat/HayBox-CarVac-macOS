"""Check the actual report descriptor linked into the pico-macos firmware."""

from pathlib import Path

from elftools.elf.elffile import ELFFile


def gamepad_descriptor():
    with Path(".pio/build/pico-macos/firmware.elf").open("rb") as stream:
        elf = ELFFile(stream)
        symbols = elf.get_section_by_name(".symtab")
        symbol, = symbols.get_symbol_by_name("_ZN9TUGamepad11_descriptorE")
        section = elf.get_section(symbol["st_shndx"])
        offset = symbol["st_value"] - section["sh_addr"]
        return section.data()[offset:offset + symbol["st_size"]]


# Generic Desktop / Game Pad, no report ID. Keep field order in sync with
# gamepad_report_t. A neutral hat is outside the 1..8 range and needs Null State.
expected = bytes.fromhex(
    "05 01 09 05 a1 01 "
    "05 01 09 30 09 31 09 32 09 35 09 33 09 34 "
    "15 00 27 ff ff 00 00 95 06 75 10 81 02 "
    "05 01 09 39 15 01 25 08 35 00 46 3b 01 95 01 75 08 81 42 "
    "05 09 19 01 29 10 15 00 25 01 95 10 75 01 81 02 c0"
)

if __name__ == "__main__":
    actual = gamepad_descriptor()
    if actual != expected:
        raise SystemExit(f"Unexpected gamepad descriptor: {actual.hex(' ')}")
    print("Verified pico-macos gamepad descriptor")
