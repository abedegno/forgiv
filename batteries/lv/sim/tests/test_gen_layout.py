"""Tests for tools/gen_layout.py, which turns the /* at: */ comments into a linker script.

Run inside the container: sim/run.sh python3 -m pytest sim/tests/test_gen_layout.py -v
"""
import re
import subprocess
import sys
from pathlib import Path

GEN = Path(__file__).resolve().parent.parent / "tools" / "gen_layout.py"


def make_tree(tmp_path, files):
    src = tmp_path / "src"
    for name, text in files.items():
        path = src / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    return src


def compile_objects(src, tmp_path, sections=("-fdata-sections",)):
    """Compiles every .c in the tree as the Makefile does, one data section per global."""
    objects = []
    for c in sorted(src.rglob("*.c")):
        obj = tmp_path / "obj" / (c.stem + ".o")
        obj.parent.mkdir(exist_ok=True)
        subprocess.run(["gcc", "-c", "-O1", *sections, "-fno-common", "-fno-pie", "-o", str(obj),
                        str(c)], check=True)
        objects.append(str(obj))
    return objects


def link(objects, out, binary):
    subprocess.run(["gcc", "-no-pie", "-o", str(binary), *objects, f"-Wl,-T,{out}/layout.ld"],
                   check=True)


def verify(src, binary):
    return subprocess.run([sys.executable, str(GEN), "--verify", str(src), str(binary)],
                          capture_output=True, text=True)


def run(src, out, objects=(), check=True):
    result = subprocess.run([sys.executable, str(GEN), str(src), str(out), *objects],
                            capture_output=True, text=True)
    if check:
        assert result.returncode == 0, result.stderr
    return result


def symbol_lines(out):
    lines = (out / "layout.ld").read_text().splitlines()
    return [line for line in lines if re.fullmatch(r"\w+ = 0x[0-9A-F]{8};", line)]


def test_ram_names_become_absolute_symbols(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_x 0x20000010, f 0x08001000 */\nextern int g_x;\n"})
    out = run(src, tmp_path / "out")
    assert "g_x = 0x20000010;" in (tmp_path / "out/layout.ld").read_text()
    assert "f" not in (tmp_path / "out/layout.ld").read_text()
    assert "0x08001000\tf" in (tmp_path / "out/code_addresses.tsv").read_text()


def test_comment_continued_over_lines(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_a 0x20000010,\n   g_b 0x20000020,\n   g_c 0x20000030 */\n"})
    run(src, tmp_path / "out")
    text = (tmp_path / "out/layout.ld").read_text()
    for line in ("g_a = 0x20000010;", "g_b = 0x20000020;", "g_c = 0x20000030;"):
        assert line in text


def test_several_names_on_one_address(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_a 0x20000010, g_alias 0x20000010 */\n",
                               "b.c": "/* at: g_a 0x20000010 */\n"})
    run(src, tmp_path / "out")
    assert sorted(symbol_lines(tmp_path / "out")) == ["g_a = 0x20000010;", "g_alias = 0x20000010;"]


def test_same_name_two_addresses_is_an_error(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_x 0x20000010 */\n", "b.c": "/* at: g_x 0x20000014 */\n"})
    result = run(src, tmp_path / "out", check=False)
    assert result.returncode == 2
    assert "g_x" in result.stderr
    assert "0x20000010" in result.stderr and "0x20000014" in result.stderr


def test_names_defined_in_c_are_not_emitted(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_def 0x20000040, g_free 0x20000044 */\n"
                                      "unsigned char g_def = 1;\nextern int g_free;\n"})
    objects = compile_objects(src, tmp_path)
    run(src, tmp_path / "out", objects)
    out = tmp_path / "out"
    assert symbol_lines(out) == ["g_free = 0x20000044;"]
    # The defined global keeps its own object, placed at its address in the fixed RAM section.
    text = (out / "layout.ld").read_text()
    assert ". = 0x0040;" in text
    assert "(.data.g_def .bss.g_def)" in text


def test_name_is_never_used_to_guess_an_address(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_20000144 0x20000148 */\nextern int g_20000144;\n"})
    run(src, tmp_path / "out")
    assert symbol_lines(tmp_path / "out") == ["g_20000144 = 0x20000148;"]


def test_referenced_name_with_no_address_is_listed(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_known 0x20000010 */\n"
                                      "extern int g_known, g_lost;\n"
                                      "int read(void) { return g_known + g_lost; }\n"})
    objects = compile_objects(src, tmp_path)
    result = run(src, tmp_path / "out", objects, check=False)
    assert result.returncode == 2
    assert "g_lost" in result.stderr
    assert "g_known" not in result.stderr


def test_called_functions_are_not_data(tmp_path):
    src = make_tree(tmp_path, {"a.c": "void GPIO_SetBits(int, int);\n"
                                      "void f(void) { GPIO_SetBits(1, 2); }\n"})
    objects = compile_objects(src, tmp_path)
    run(src, tmp_path / "out", objects)


def test_fixed_regions_are_reserved_in_the_binary(tmp_path):
    # qemu-user puts the guest stack at 0x40000000 unless the binary already holds that range.
    src = make_tree(tmp_path, {"a.c": "/* at: g_x 0x20000010 */\n"})
    run(src, tmp_path / "out")
    text = (tmp_path / "out/layout.ld").read_text()
    assert ".sim_ram 0x20000000 : SUBALIGN(1)" in text
    assert ".sim_periph 0x40000000 (NOLOAD)" in text and ". = 0x30000;" in text
    assert ".sim_scs 0xE000E000 (NOLOAD)" in text and ". = 0x1000;" in text


PROGRAM = """/* at: g_def 0x20000040, g_word 0x20000044, g_zero 0x20000048, g_free 0x2000004C */
#include <stdio.h>
unsigned char g_def = 1;
unsigned int g_word = 0x12345678;
unsigned short g_zero;
extern unsigned int g_free;
int main(void) {
    printf("%p %u %p %x %p %u %p\\n", (void *)&g_def, g_def, (void *)&g_word, g_word,
           (void *)&g_zero, g_zero, (void *)&g_free);
    return 0;
}
"""


def test_initialisers_survive_and_globals_sit_at_their_address(tmp_path):
    src = make_tree(tmp_path, {"a.c": PROGRAM})
    objects = compile_objects(src, tmp_path)
    run(src, tmp_path / "out", objects)
    link(objects, tmp_path / "out", tmp_path / "prog")
    printed = subprocess.run([str(tmp_path / "prog")], capture_output=True, text=True,
                             check=True).stdout.split()
    assert printed == ["0x20000040", "1", "0x20000044", "12345678", "0x20000048", "0",
                       "0x2000004c"]
    result = verify(src, tmp_path / "prog")
    assert result.returncode == 0, result.stderr


def test_verify_catches_a_global_off_its_address(tmp_path):
    # Without -fdata-sections the globals sit in plain .data, which the layout does not place.
    src = make_tree(tmp_path, {"a.c": PROGRAM})
    run(src, tmp_path / "out", compile_objects(src, tmp_path))
    plain = compile_objects(src, tmp_path, sections=())
    link(plain, tmp_path / "out", tmp_path / "prog")
    result = verify(src, tmp_path / "prog")
    assert result.returncode == 2
    assert "g_def" in result.stderr and "g_word" in result.stderr
    assert "g_free" not in result.stderr


def test_globals_below_their_alignment_are_listed(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_words 0x20000042, g_bytes 0x2000004B */\n"
                                      "unsigned int g_words[2];\nunsigned char g_bytes[3];\n"})
    run(src, tmp_path / "out", compile_objects(src, tmp_path))
    rows = (tmp_path / "out/misaligned.tsv").read_text().splitlines()
    assert rows[0] == "address\tname\tsize\talignment\tsection"
    # GCC gives arrays word alignment at -O1 on ARM, even arrays of bytes.
    assert rows[1:] == ["0x20000042\tg_words\t8\t4\t.bss.g_words",
                        "0x2000004B\tg_bytes\t3\t4\t.bss.g_bytes"]


def test_global_defined_twice_is_an_error(tmp_path):
    src = make_tree(tmp_path, {"a.c": "/* at: g_s 0x20000010 */\nstatic int g_s = 1;\n"
                                      "int *pa(void) { return &g_s; }\n",
                               "b.c": "static int g_s = 2;\nint *pb(void) { return &g_s; }\n"})
    result = run(src, tmp_path / "out", compile_objects(src, tmp_path), check=False)
    assert result.returncode == 2
    assert "g_s is defined in more than one object" in result.stderr


def test_initial_ram_table_takes_the_address_from_the_comment(tmp_path):
    # The start-up copy sources: the table gives where each is copied to, from its comment,
    # never from its name, and its size from the object.
    src = make_tree(tmp_path, {
        "data/initial_ram_20000010.c": "/* at: initial_ram_20000010 0x20000040 */\n"
                                       "unsigned char initial_ram_20000010[0x3] = {1, 2, 3};\n",
        "data/initial_ram_20000020.c": "/* at: initial_ram_20000020 0x20000020 */\n"
                                       "unsigned char initial_ram_20000020[0x12] = {4};\n"})
    run(src, tmp_path / "out", compile_objects(src, tmp_path))
    text = (tmp_path / "out/initial_ram.c").read_text()
    assert "extern unsigned char initial_ram_20000010[];" in text
    entries = re.findall(r"\{(\w+), (0x[0-9A-F]{8}), (\d+)\}", text)
    assert entries == [("initial_ram_20000020", "0x20000020", "18"),
                       ("initial_ram_20000010", "0x20000040", "3")]
    assert "const unsigned sim_initial_ram_count = 2;" in text


def test_initial_ram_without_an_address_is_an_error(tmp_path):
    src = make_tree(tmp_path, {"data/a.c": "unsigned char initial_ram_20000010[2] = {1, 2};\n",
                               "b.c": "/* at: initial_ram_20000030 0x20000030 */\n"})
    result = run(src, tmp_path / "out", compile_objects(src, tmp_path), check=False)
    assert result.returncode == 2
    assert "initial_ram_20000010 has no address in any at comment" in result.stderr
    assert "initial_ram_20000030 is not defined by any object" in result.stderr
