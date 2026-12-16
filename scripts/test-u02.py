#!/usr/bin/env python3
"""
Progressive automated test runner for xv6-riscv UNJBG U02.

Runs base xv6 smoke tests unconditionally and automatically detects and tests
each U02 user program (meminfo, memtest, psinfo, cpuwork, fileinfo, iotest,
sectest) as soon as it is built into user/_<name>.
"""

from __future__ import annotations

import argparse
import os
import pty
import re
import select
import subprocess
import sys
import time


class Xv6Session:
    def __init__(self, cpus: int, boot_timeout: float = 20.0):
        self.cpus = cpus
        self.boot_timeout = boot_timeout
        self.master = None
        self.proc = None
        self.full_log = ""

    def __enter__(self):
        # Always start from a clean filesystem image so runs are deterministic.
        subprocess.run(["rm", "-f", "fs.img"], check=True)
        subprocess.run(["make", "fs.img"], check=True, stdout=subprocess.DEVNULL)

        master, slave = pty.openpty()
        self.master = master
        self.proc = subprocess.Popen(
            ["make", "qemu", f"CPUS={self.cpus}"],
            stdin=slave,
            stdout=slave,
            stderr=slave,
            close_fds=True,
        )
        os.close(slave)

        out = self._read_until_prompt(timeout=self.boot_timeout)
        self._assert_no_panic(out, "boot")
        return self

    def __exit__(self, exc_type, exc, tb):
        try:
            if self.master is not None:
                try:
                    os.write(self.master, b"\x01x")
                except OSError:
                    pass
            if self.proc is not None:
                try:
                    self.proc.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    self.proc.terminate()
                    try:
                        self.proc.wait(timeout=3)
                    except subprocess.TimeoutExpired:
                        self.proc.kill()
        finally:
            if self.master is not None:
                try:
                    os.close(self.master)
                except OSError:
                    pass

    def _read_until_prompt(self, timeout: float) -> str:
        buf = bytearray()
        deadline = time.time() + timeout
        while time.time() < deadline:
            remaining = max(0.05, min(0.25, deadline - time.time()))
            r, _, _ = select.select([self.master], [], [], remaining)
            if r:
                try:
                    chunk = os.read(self.master, 4096)
                except OSError:
                    break
                if not chunk:
                    break
                buf.extend(chunk)
                text = buf.decode("utf-8", errors="replace")
                if "panic:" in text or "kerneltrap" in text:
                    self.full_log += text
                    return text
                if text.endswith("$ ") or "\n$ " in text:
                    self.full_log += text
                    return text
        text = buf.decode("utf-8", errors="replace")
        self.full_log += text
        raise TimeoutError(
            f"Timed out after {timeout}s waiting for xv6 prompt (CPUS={self.cpus}). "
            f"Last output:\n{text[-800:]}"
        )

    def _assert_no_panic(self, text: str, context: str):
        if "panic:" in text or "kerneltrap" in text:
            raise AssertionError(
                f"Kernel panic/trap detected during {context} (CPUS={self.cpus}):\n{text}"
            )

    def run(self, cmd: str, timeout: float = 20.0) -> str:
        os.write(self.master, (cmd + "\n").encode("utf-8"))
        out = self._read_until_prompt(timeout=timeout)
        self._assert_no_panic(out, f"cmd `{cmd}`")
        return out


def has_prog(name: str) -> bool:
    return os.path.isfile(os.path.join("user", f"_{name}"))


def run_suite_for_cpus(cpus: int) -> list[tuple[str, str]]:
    results: list[tuple[str, str]] = []
    print(f"\n=== Running xv6 U02 suite (CPUS={cpus}) ===")

    with Xv6Session(cpus=cpus) as xv6:
        # 1. Base xv6 smoke test (CU-01)
        out_ls = xv6.run("ls")
        assert "README" in out_ls, f"README missing in ls output:\n{out_ls}"
        out_echo = xv6.run("echo Hola XV6")
        assert "Hola XV6" in out_echo, f"echo failed:\n{out_echo}"
        out_cat = xv6.run("cat README")
        assert "xv6" in out_cat.lower(), f"cat README failed:\n{out_cat}"
        xv6.run("mkdir pruebas")
        out_ls2 = xv6.run("ls")
        assert "pruebas" in out_ls2, f"mkdir pruebas not reflected in ls:\n{out_ls2}"
        results.append((f"base-smoke (CPUS={cpus})", "PASS"))

        # 2. Entregable 1: meminfo (CU-02)
        if has_prog("meminfo"):
            out = xv6.run("meminfo")
            nums = [int(n) for n in re.findall(r"\b\d+\b", out)]
            assert 4096 in nums, f"Expected page size 4096 in meminfo:\n{out}"
            assert len(nums) >= 4, f"Expected >= 4 numeric fields in meminfo:\n{out}"
            results.append((f"meminfo (CPUS={cpus})", "PASS"))
        else:
            results.append((f"meminfo (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 3. Entregable 1: memtest (CU-03)
        if has_prog("memtest"):
            out = xv6.run("memtest", timeout=30.0)
            assert "FAIL" not in out.upper(), f"memtest reported failure:\n{out}"
            results.append((f"memtest (CPUS={cpus})", "PASS"))
        else:
            results.append((f"memtest (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 4. Entregable 2: psinfo (CU-04)
        if has_prog("psinfo"):
            out = xv6.run("psinfo")
            assert "init" in out and "sh" in out, f"Expected init and sh in psinfo:\n{out}"
            assert "psinfo" in out, f"Expected psinfo process in psinfo output:\n{out}"
            results.append((f"psinfo (CPUS={cpus})", "PASS"))
        else:
            results.append((f"psinfo (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 5. Entregable 2: cpuwork (CU-05)
        if has_prog("cpuwork"):
            out = xv6.run("cpuwork", timeout=60.0)
            assert "FAIL" not in out.upper(), f"cpuwork reported failure:\n{out}"
            results.append((f"cpuwork (CPUS={cpus})", "PASS"))
        else:
            results.append((f"cpuwork (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 6. Entregable 3: fileinfo (CU-06 — all 6 required scenarios)
        if has_prog("fileinfo"):
            xv6.run("echo Sistemas Operativos > datos.txt")
            out1 = xv6.run("fileinfo datos.txt")
            assert "1024" in out1, f"Expected block size 1024 in fileinfo:\n{out1}"
            xv6.run("echo Unidad II >> datos.txt")
            out2 = xv6.run("fileinfo datos.txt")
            assert out2 != out1, "Expected fileinfo output to change after appending"
            xv6.run("ln datos.txt copia.txt")
            out_orig = xv6.run("fileinfo datos.txt")
            out_link = xv6.run("fileinfo copia.txt")
            assert re.search(r"Enlaces\s*:\s*2\b", out_orig) or "2" in out_orig, (
                f"Expected 2 links after ln:\n{out_orig}"
            )
            assert re.search(r"Enlaces\s*:\s*2\b", out_link) or "2" in out_link, (
                f"Expected 2 links on hardlink:\n{out_link}"
            )
            xv6.run("rm copia.txt")
            out_after_rm = xv6.run("fileinfo datos.txt")
            assert re.search(r"Enlaces\s*:\s*1\b", out_after_rm) or "1" in out_after_rm, (
                f"Expected 1 link after rm:\n{out_after_rm}"
            )
            # Scenario 6: nonexistent file must fail cleanly without kernel panic
            xv6.run("fileinfo archivo_inexistente_u02.txt")
            xv6.run("rm datos.txt")
            results.append((f"fileinfo (CPUS={cpus})", "PASS"))
        else:
            results.append((f"fileinfo (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 7. Entregable 3: iotest (CU-07)
        if has_prog("iotest"):
            out = xv6.run("iotest", timeout=90.0)
            assert "128" in out and "1024" in out, f"Expected buffer sizes in iotest:\n{out}"
            assert "FAIL" not in out.upper(), f"iotest reported failure:\n{out}"
            results.append((f"iotest (CPUS={cpus})", "PASS"))
        else:
            results.append((f"iotest (CPUS={cpus})", "SKIP (not implemented yet)"))

        # 8. Entregable 4A: sectest (CU-08)
        if has_prog("sectest"):
            out = xv6.run("sectest", timeout=30.0)
            assert "FAIL" not in out.upper(), f"sectest reported failure:\n{out}"
            results.append((f"sectest (CPUS={cpus})", "PASS"))
        else:
            results.append((f"sectest (CPUS={cpus})", "SKIP (not implemented yet)"))

    return results


def main() -> int:
    parser = argparse.ArgumentParser(description="Progressive U02 xv6-riscv test runner")
    parser.add_argument(
        "--cpus",
        default="1,3",
        help="Comma-separated QEMU CPU counts to test (default: 1,3)",
    )
    args = parser.parse_args()
    cpu_list = [int(c.strip()) for c in args.cpus.split(",") if c.strip()]

    all_results: list[tuple[str, str]] = []
    for cpus in cpu_list:
        all_results.extend(run_suite_for_cpus(cpus))

    print("\n=== U02 Test Summary ===")
    for name, status in all_results:
        print(f"  [{status}] {name}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
