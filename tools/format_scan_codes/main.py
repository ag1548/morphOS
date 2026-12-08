from pathlib import Path
import re

def parse_line(line: str):
    return re.match(r"^\s*(?P<byte>0x[a-zA-Z0-9][a-zA-Z0-9])(?P<comma>,)?\s*(?P<description>.*)$", line, re.I)

final_entries = []
def print_the_line(entries, previous_entries):
    global final_entries
    final_entries.append(list(previous_entries + entries))

previous_entries = None
def build_output(entries: list[str]):
    global previous_entries
    if not previous_entries:
        previous_entries = []
    if ',' in entries:
        previous_entries += entries[:1]
    else:
        print_the_line(entries, previous_entries)
        previous_entries = None

def process_lines(lines: list[str]):
    for line in lines:
        result = parse_line(line)
        if not result:
            continue
        build_output([r for r in result.groups() if r])


def print_final_output():

    # print("enum SCAN_CODE_SET_1_0xE0_PRESSED : unsigned char {")
    print("enum SCAN_CODE_SET_1_0xE0_RELEASED : unsigned char {")
    for entry in final_entries:
        pressed = entry[-1]
        for idx,byte_ in enumerate(entry[1:-1]):
            print(f"  {pressed.strip().upper().replace(" ", "_").replace("(", "").replace(")", "").replace("\"", "").replace("/", "FORWARDSLASH"):50}   = {byte_};")
    print("};")


def main():
    # input_file = Path("input.txt")
    input_file = Path("input2.txt")
    lines = input_file.read_text().splitlines()
    process_lines(lines)
    print_final_output()

if __name__ == "__main__":
    main()
