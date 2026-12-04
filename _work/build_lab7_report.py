# -*- coding: utf-8 -*-
"""以 lab4 的实验报告模板为基础，生成 lab7 实验报告。

做法：克隆 lab4 的 docx（官方“深圳大学实验报告”版式），保留封面与
“指导教师批阅意见/备注”部分，重写封面的实验项目名称与日期，并重写
正文表格前四行的内容；正文段落直接复用模板中原有段落的 pPr 与 run
格式，因此字号、行距、对齐方式与模板完全一致。
"""
import copy
from pathlib import Path

from docx import Document
from docx.oxml import OxmlElement
from docx.oxml.ns import qn

ROOT = Path(r"D:\Work\studywork\Object-oriented programming")
TPL = ROOT / "lab4" / "lab-4 黄涛2024280357.docx"
OUT = ROOT / "lab7" / "实验报告" / "lab7-黄涛 2024280357.docx"
SRC = ROOT / "lab7"
OUT_BASIC = SRC / "out-basic.txt"

BODY_FONT_PT = 12


# ---------- 低层工具 ----------

def rpr_of(par):
    for r in par.runs:
        if r._element.rPr is not None:
            return copy.deepcopy(r._element.rPr)
    return None


def make_para(pPr, rpr, text):
    p = OxmlElement("w:p")
    if pPr is not None:
        p.append(copy.deepcopy(pPr))
    if text:
        r = OxmlElement("w:r")
        if rpr is not None:
            r.append(copy.deepcopy(rpr))
        t = OxmlElement("w:t")
        t.set(qn("xml:space"), "preserve")
        t.text = text
        r.append(t)
        p.append(r)
    return p


class Writer:
    def __init__(self, cell):
        self.cell = cell
        self.tc = cell._tc

    def clear_keep_title(self):
        ps = self.tc.findall(qn("w:p"))
        for p in ps[1:]:
            self.tc.remove(p)
        return ps[0]

    def add(self, pPr, rpr, text):
        self.tc.append(make_para(pPr, rpr, text))


def rewrite_cell(cell, styles, blocks):
    """blocks: [(kind, text)]，kind ∈ n(正文) b(小标题) c(代码/输出) t(标题，忽略)"""
    w = Writer(cell)
    w.clear_keep_title()
    for kind, text in blocks:
        pPr, rpr = styles[kind]
        w.add(pPr, rpr, text)


# ---------- 主流程 ----------

doc = Document(str(TPL))
paras = doc.paragraphs

# --- 封面：实验项目名称 ---
cover = paras[7]
assert "实验项目名称" in cover.text, cover.text
cover.runs[6].text = "机器人小队管理系统"
cover.runs[7].text = "      " + cover.runs[7].text

# --- 封面：实验时间 / 提交时间 ---
p_time = paras[17]
assert "实验时间" in p_time.text, p_time.text
p_time.runs[5].text = "12"          # 月
p_time.runs[7].text = "4"           # 日

p_sub = paras[19]
assert "提交时间" in p_sub.text, p_sub.text
p_sub.runs[6].text = "1"
p_sub.runs[7].text = "2"
p_sub.runs[9].text = "5"

# --- 正文表格 ---
tbl = doc.tables[0]
rows = tbl.rows

title0 = rows[0].cells[0].paragraphs[0]
title1 = rows[1].cells[0].paragraphs[0]
title2 = rows[2].cells[0].paragraphs[0]
title3 = rows[3].cells[0].paragraphs[0]
assert "实验目的" in title0.text, title0.text
assert "实验思路" in title1.text, title1.text
assert "实验过程" in title2.text, title2.text
assert "实验总结" in title3.text, title3.text

c0 = rows[0].cells[0].paragraphs
c2 = rows[2].cells[0].paragraphs

styles = {
    "n": (c0[1]._p.pPr, rpr_of(c0[1])),      # 正文：左对齐、1.15 倍行距、段后 3 磅
    "b": (c2[1]._p.pPr, rpr_of(c2[1])),      # 小标题：加粗、段前 4 磅
    "c": (c2[3]._p.pPr, rpr_of(c2[3])),      # 代码/输出：单倍行距、无段距
}

# ========== 实验目的与要求 ==========
purpose = [
    ("n", "本次实验设计一个机器人小队管理程序。程序用 Robot 类描述机器人的名称、能量和攻击力，"
          "用 Team 类描述由 3 个机器人组成的小队，并统计小队战斗力与机器人对象的累计创建数量。"),
    ("n", "1. 掌握类的定义方法，理解私有数据成员与公有成员函数的划分。"),
    ("n", "2. 掌握构造函数重载，能用不同的构造函数创建对象。"),
    ("n", "3. 理解复制构造函数的作用，区分用已有对象初始化新对象和给已有对象赋值。"),
    ("n", "4. 掌握静态数据成员的定义与使用，统计累计创建的机器人对象数量。"),
    ("n", "5. 掌握对象数组成员的使用，理解创建对象时成员数组的构造过程。"),
]
rewrite_cell(rows[0].cells[0], styles, purpose)

# ========== 实验思路 ==========
idea = [
    ("n", "Robot 类用 string 保存名称，用 int 保存能量和攻击力，用静态成员 total 记录累计创建的"
          "机器人对象数量。四个构造函数在完成属性初始化后都使 total 加 1，total 在类外定义为 0。"
          "复制构造函数按成员逐个复制，使新对象与原对象各自持有一份数据。"),
    ("n", "Team 类保存小队名称和 3 个 Robot 成员数组。setMember 先判断下标是否在 0～2 之间，"
          "不合法时给出提示并直接返回；getTotalPower 通过 Robot 的 getPower 成员函数累加成员的攻击力。"
          "main 按题目给出的顺序创建 r1～r4，修改 r4 后比较 r3 与 r4，再把 r1、r2、r4 装入“银河战队”，"
          "最后输出累计创建数量。"),
    ("n", "改进版把四个构造函数改为委托构造，属性赋值和计数语句只写在带全部参数的构造函数中，"
          "其余构造函数通过委托完成初始化。"),
]
rewrite_cell(rows[1].cells[0], styles, idea)

# ========== 实验过程及结果 ==========
basic_src = (SRC / "lab7-basic.cpp").read_text(encoding="utf-8").rstrip("\n").split("\n")
impr_src = (SRC / "lab7-improved.cpp").read_text(encoding="utf-8").rstrip("\n").split("\n")
run_out = OUT_BASIC.read_text(encoding="utf-8").rstrip("\n").split("\n")

process = [
    ("b", "一、Robot 类与 Team 类的实现"),

    ("b", "1. 编写的代码"),
]
process += [("c", line if line else " ") for line in basic_src]
process += [
    ("b", "2. 改进后的代码"),
]
process += [("c", line if line else " ") for line in impr_src]
process += [
    ("b", "3. 运行结果与比较"),
    ("n", "两版程序的控制台输出完全一致，内容如下。"),
]
process += [("c", line if line else " ") for line in run_out]
process += [
    ("n", "程序的输出可以分成三部分。前 4 行说明创建 r1～r4 后累计数量为 4；随后两次显示 r3 与 r4 的信息，"
          "可以看到 r4 的攻击力由 30 增加到 40，而 r3 仍为 30；创建 Team 对象后累计数量由 4 变为 7，"
          "说明成员数组中的 3 个 Robot 对象各自调用了默认构造函数。把 r1、r2、r4 赋给数组成员时使用的是赋值，"
          "不再调用构造函数，因此数量保持 7。"),

    ("b", "二、对象数量与对象属性的分析"),

    ("b", "1. 构造与赋值的区别"),
    ("n", "创建 r1、r2、r3 时分别调用了不同的构造函数，创建 r4 时调用了复制构造函数，四次构造使 total 由 0 变为 4。"
          "Team 类的成员数组在对象创建时自动构造，3 个 Robot 对象又调用默认构造函数，total 变为 7。"),
    ("n", "向成员数组赋值时执行的是复制赋值运算符。Robot 自己定义了复制构造函数之后，编译器不再隐式生成复制赋值运算符，"
          "g++ 在 -Wall 下给出 -Wdeprecated-copy 警告，所以在类中把 operator= 显式声明为 default。"
          "赋值不创建新对象，total 保持 7，这与题目给出的说明一致。"),

    ("b", "2. 复制构造的独立性"),
    ("n", "r4(r3) 调用复制构造函数，r4 的名称、能量和攻击力与 r3 相同。r4.upgrade(10) 只修改 r4 的 power，"
          "r3 的 power 仍为 30。Robot 的数据成员是 string 和两个 int，按成员复制后两个对象各自持有一份数据，"
          "修改其中一个不会影响另一个。若类中用指针保存动态数据，只复制指针会使两个对象共用同一块内存，"
          "这时需要在复制构造函数中重新分配内存。"),

    ("b", "3. 下标检查的作用"),
    ("n", "调用 team.setMember(3, r1) 时下标越界，程序输出提示并直接返回，成员数组中的 3 个对象保持不变，"
          "没有访问数组以外的内存。小队总攻击力为 10 + 10 + 40 = 60，与显示的成员信息一致。"),

    ("n", "实验结论：构造函数负责创建并初始化对象，复制构造函数负责用已有对象初始化新对象，两者都会使 total 增加；"
          "赋值只改变已有对象的数据，不会增加数量。静态数据成员属于整个类，可以在创建任何对象之前通过 "
          "Robot::getTotal() 访问。改进版用委托构造函数把属性初始化和计数集中到一处，程序输出与初版相同，"
          "说明改造没有改变程序的行为。"),
]
rewrite_cell(rows[2].cells[0], styles, process)

# ========== 实验总结 ==========
summary = [
    ("n", "通过本次实验，我练习了类的定义、构造函数重载、复制构造函数、静态数据成员和对象数组成员的使用。"
          "编写 Robot 类的四个构造函数时，每个函数都要完成属性初始化并使 total 加 1，这让我注意到构造函数的任务是"
          "“创建对象并给出初始状态”。观察 total 由 0 变为 4、再变为 7 的过程，比单看代码更容易理解构造、复制构造"
          "和赋值三者的区别：前两者产生新对象，后者只改变已有对象的数据。"),
    ("n", "Team 类包含 3 个 Robot 成员数组，创建 Team 对象时数组元素自动调用默认构造函数，因此数量由 4 增加到 7。"
          "向成员赋值时不会调用复制构造函数，数量保持不变。这一点与题目给出的说明一致，也说明对象的构造只发生在"
          "对象创建的时刻。setMember 中的下标检查让程序在传入非法下标时给出提示而不越界访问，"
          "把这种检查放在类的成员函数中，可以避免调用者重复判断。"),
    ("n", "两版代码的输出完全相同。改进版把属性初始化和计数语句集中到带全部参数的构造函数中，其余构造函数通过"
          "委托构造完成初始化，减少了重复代码；同时把 operator= 显式声明为 default，消除了 -Wall 下关于隐式"
          "复制赋值的警告。经过这次修改，我认识到复制构造函数与复制赋值运算符应当成对考虑，类的设计要在编译器的"
          "提示中不断完善。"),
]
rewrite_cell(rows[3].cells[0], styles, summary)

# ========== 删除模板残留的截图段落 ==========
body = doc.element.body
removed = 0
for p in body.findall(qn("w:p")):
    if p.find(".//" + qn("w:pict")) is not None or p.find(".//" + qn("w:drawing")) is not None:
        body.remove(p)
        removed += 1

OUT.parent.mkdir(parents=True, exist_ok=True)
doc.save(str(OUT))
print("saved:", OUT, "%.1f KB" % (OUT.stat().st_size / 1024), "| removed pict paras:", removed)
print("basic lines:", len(basic_src), "improved lines:", len(impr_src), "output lines:", len(run_out))
