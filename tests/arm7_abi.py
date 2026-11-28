"""DrZ80's ARM7 assembly cannot interwork with Thumb C callbacks."""
import sys
required = {"neoZ80Execute", "neoZ80RebasePC", "neoZ80RebaseSP", "neoZ80In", "neoZ80Out"}
found = set()
for line in sys.stdin:
    fields = line.split()
    if len(fields) >= 8 and fields[-1] in required and fields[4] == "GLOBAL":
        assert int(fields[1], 16) & 1 == 0, f"Thumb callback: {fields[-1]}"
        found.add(fields[-1])
assert found == required, f"Missing ARM7 ABI symbols: {required - found}"
print("DrZ80 ARM7 callback ABI passed")
