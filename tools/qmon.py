#!/usr/bin/env python3
r"""QEMU monitor 小工具:连接 monitor 的 unix socket,执行命令,输出干净的文本。

用法:
    # 1. 先把 QEMU 起起来,把 monitor 暴露成一个 socket
    qemu-system-i386 -m 32M -boot b -hda build/hd.img \
        -display none -monitor unix:/tmp/qmon.sock,server,nowait &

    # 2. 用本脚本问它问题
    python3 tools/qmon.py "info registers" "xp/16xb $eip"

环境变量 QMON_SOCK 可以改 socket 路径(默认 /tmp/qmon.sock)。
"""
import os
import re
import socket
import sys
import time

SOCK = os.environ.get("QMON_SOCK", "/tmp/qmon.sock")
ANSI = re.compile(r'\x1b\[[0-9;]*[A-Za-z]')


def connect(path, timeout=10):
    """等 socket 出现并连上(QEMU 启动需要一点时间)。"""
    deadline = time.time() + timeout
    while time.time() < deadline:
        if os.path.exists(path):
            try:
                s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
                s.connect(path)
                return s
            except OSError:
                pass
        time.sleep(0.1)
    raise SystemExit("连不上 monitor socket: " + path)


def read_until_prompt(s, timeout=3):
    """一直读到出现 (qemu) 提示符为止。"""
    buf = b""
    end = time.time() + timeout
    while time.time() < end:
        try:
            chunk = s.recv(65536)
        except socket.timeout:
            continue
        if not chunk:
            break
        buf += chunk
        if b"(qemu)" in buf:
            break
    return buf.decode(errors="replace")


def clean(text):
    """去掉 readline 回显和 ANSI 转义序列。"""
    text = ANSI.sub("", text).replace("\r", "")
    lines = [l for l in text.splitlines() if l.strip()]
    lines = [l for l in lines if not l.strip().startswith("(qemu)")]
    if lines:                      # 第一行是命令回显,扔掉
        lines = lines[1:]
    return "\n".join(lines)


def main():
    s = connect(SOCK)
    s.settimeout(1.0)
    read_until_prompt(s)           # 吃掉欢迎信息
    for cmd in sys.argv[1:]:
        s.sendall(cmd.encode() + b"\n")
        print("$ " + cmd)
        print(clean(read_until_prompt(s)))
        print()
    s.sendall(b"quit\n")


if __name__ == "__main__":
    main()
