#!/usr/bin/env python3
# usage: gen_host_stubs.py <include/uibase> <out.h>
# Writes Unimplemented<Interface> bases whose pure virtuals warn and return an
# empty value, so a host overrides only what it really implements.
import pathlib
import re
import sys

inc, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
CLASSES = {"IOrganizer": "imoinfo.h"}


def pure_virtuals(header, cls):
    s = (inc / header).read_text(errors="ignore")
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    m = re.search(r"class\s+(?:QDLLEXPORT\s+)?%s\b(?!\s*;)[^;{]*\{" % cls, s)
    depth, i = 1, m.end()
    while depth:
        depth += {"{": 1, "}": -1}.get(s[i], 0)
        i += 1
    return re.findall(r"virtual\b(?:(?!virtual\b)[^;{}])*?=\s*0\s*;", s[m.end() : i])


text = ["#pragma once", "#include <QtGlobal>"]
text += [f"#include <uibase/{h}>" for h in CLASSES.values()]
for cls, header in CLASSES.items():
    text += ["", f"struct Unimplemented{cls} : public MOBase::{cls} {{", "  using namespace_ = void;"]
    text.pop()
    for decl in pure_virtuals(header, cls):
        decl = " ".join(decl.split()).removeprefix("virtual ")
        decl = re.sub(r"\s*=\s*0\s*;$", "", decl)
        name = re.search(r"(\w+)\s*\(", decl.replace("[[nodiscard]]", "")).group(1)
        head = decl.split(name)[0]
        if "&" in head and "*" not in head:
            sys.exit(f"{cls}::{name} returns a reference; override it by hand")
        body = f'qWarning("GMM does not implement {cls}::{name} yet");'
        if not re.search(r"\bvoid\s*$", head.strip() + " ") or "*" in head:
            # Version has no default constructor
            body += " return Version(0, 0, 0);" if head.strip() == "Version" else " return {};"
        text.append(f"  {decl} override {{ {body} }}")
    text.append("};")
out.write_text("\n".join(text).replace("\nstruct ", "\nusing namespace MOBase;\nstruct ", 1) + "\n")
