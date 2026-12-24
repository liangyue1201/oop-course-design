#!/usr/bin/env python3
"""12 月 24 日整体审查后的交互回归测试（标准库，无第三方依赖）。"""

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parent.parent
SOURCES = [
    "src/main.cpp",
    "src/TextReader.cpp",
    "src/WordCounter.cpp",
    "src/WordStat.cpp",
    "src/Sorter.cpp",
]


def run(app, cwd, stdin, timeout=8):
    completed = subprocess.run(
        [str(app)],
        cwd=str(cwd),
        input=stdin.encode("utf-8"),
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        timeout=timeout,
    )
    return completed.returncode, completed.stdout.decode("utf-8", "replace")


def check(condition, message):
    if not condition:
        raise AssertionError(message)


def main():
    with tempfile.TemporaryDirectory(prefix="oop_regression_") as temp_dir:
        work = Path(temp_dir)
        app = work / "app.exe"
        subprocess.run(
            ["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-o", str(app)]
            + [str(ROOT / source) for source in SOURCES],
            check=True,
        )
        shutil.copytree(ROOT / "tests", work / "tests")
        (work / "my sample.txt").write_text("The the cat\n", encoding="utf-8")
        (work / "long.txt").write_text("A" * 200 + "\n", encoding="utf-8")

        code, out = run(
            app,
            work,
            "1\ntests\\sample_small.txt\n4\nThe\n4\n  THE  \n4\nDON\u2019T\n0\n",
        )
        check(code == 0, "查询测试退出码应为 0")
        check("The 出现了 5 次" in out, "The 应按 the 查到 5 次")
        check("THE 出现了 5 次" in out, "查询应忽略首尾空白和大小写")
        check("DON\u2019T 出现了 1 次" in out, "弯引号查询应归一化为撇号")
        print("PASS 查询归一化（大小写、空白、弯引号）")

        code, out = run(app, work, "abc\n2abc\n0\n")
        check(code == 0, "非法菜单输入不应导致异常退出")
        check(out.count("输入的不是数字") == 2, "非法菜单输入应提示并继续")
        check("已经写到 result.txt" not in out, "2abc 不应执行导出")
        check(out.rstrip().endswith("再见"), "输入 0 后应正常结束")
        print("PASS 菜单整行解析（abc、2abc）")

        code, out = run(app, work, "")
        check(code == 0, "EOF 应正常退出")
        check(out.rstrip().endswith("再见"), "EOF 后应打印再见")
        check(len(out) < 5000, "EOF 不应反复打印菜单")
        print("PASS EOF 正常结束")

        code, out = run(app, work, "1\nmy sample.txt\n7\n0\n")
        check(code == 0, "带空格文件名应能读入")
        check("总词数      3" in out, "带空格文件应统计 3 个词")
        check("不重复词数  2" in out, "带空格文件应有 2 个不同词")
        print("PASS 文件名整行读取（含空格）")

        original = "The the cat\n"
        (work / "result.txt").write_text(original, encoding="utf-8")
        code, out = run(app, work, "1\nresult.txt\n2\n0\n")
        check(code == 0, "拒绝覆盖时应正常返回菜单")
        check("避免覆盖原文" in out, "应以当前输入文件为 result.txt 时拒绝覆盖")
        check((work / "result.txt").read_text(encoding="utf-8") == original,
              "拒绝覆盖时原文件内容不应变化")
        print("PASS 拒绝覆盖当前输入文件")

        code, out = run(app, work, "1\ntests\\sample_small.txt\n3\n3\n0\n")
        check(code == 0, "按频次显示前 3 个应正常退出")
        check("  3   " in out and "  4   " not in out, "N=3 应只显示 3 行")
        print("PASS 前 N 个参数 3")

        code, out = run(app, work, "1\ntests\\sample_small.txt\n5\n6\n0\n")
        check(code == 0, "按字母显示前 6 个应正常退出")
        check("按字母排的前 6 个" in out, "应输出按字母排序的标题")
        expected_words = ["a", "and", "answer", "ask", "cat", "dog"]
        lines = out.splitlines()
        actual_words = []
        for line in lines:
            parts = line.split()
            if len(parts) >= 3 and parts[0].isdigit() and 1 <= int(parts[0]) <= 6:
                if parts[1] in expected_words and parts[1] not in actual_words:
                    actual_words.append(parts[1])
        check(actual_words == expected_words,
              "插入排序应按字母输出 a, and, answer, ask, cat, dog，实际为 %r" % actual_words)
        print("PASS 按字母排序使用插入排序且结果正确")

        code, out = run(
            app, work, "1\ntests\\sample_punct_only.txt\n6\n\n0\n"
        )
        check(code == 0, "空结果画图不应崩溃")
        check("一个词都没统计到，画不了柱子" in out, "空结果应给出提示")
        print("PASS 空结果画柱状图")

        (work / "result.txt").unlink()
        code, out = run(app, work, "1\ntests\\sample_small.txt\n2\n0\n")
        check(code == 0, "导出应正常退出")
        check("已经写到 result.txt" in out, "正常导出应有成功提示")
        lines = (work / "result.txt").read_text(encoding="utf-8").splitlines()
        check(len(lines) == 15, "sample_small 导出应为表头加 14 行")
        check(lines[0] == "word\tcount", "导出表头应正确")
        check(lines[1] == "the\t5", "导出应按频次降序")
        print("PASS 导出结果文件（15 行，表头正确）")

        code, out = run(app, work, "1\nlong.txt\n7\n0\n")
        check(code == 0, "超长串不应导致异常")
        check("总词数      0" in out, "200 字符候选串应被过滤")
        check("读过行数    1" in out and "跳过空行    1" in out,
              "过滤后无有效词的行应计入跳过行")
        print("PASS 超长候选串过滤及跳过行计数")

        print("ALL PASS")


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        raise
