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


def compile_objects(src, tmp_path):
    """Compiles every .c in the tree as the Makefile does, one data section per global."""
    objects = []
    for c in sorted(src.rglob("*.c")):
        obj = tmp_path / "obj" / (c.stem + ".o")
        obj.parent.mkdir(exist_ok=True)
        subprocess.run(["gcc", "-c", "-fdata-sections", "-fno-common", "-fno-pie", "-o", str(obj), str(c)],
                       check=True)
        objects.append(str(obj))
    return objects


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
    assert ".sim_ram 0x20000000 (NOLOAD)" in text
    assert ".sim_periph 0x40000000 (NOLOAD)" in text and ". = 0x30000;" in text
    assert ".sim_scs 0xE000E000 (NOLOAD)" in text and ". = 0x1000;" in text
