#!/usr/bin/env python3
"""Покрытие тестами для C++ проекта: gcov + собственный HTML-отчёт.

Запуск из папки cpp: make coverage
Результат: build/coverage/index.html и файлы с построчным покрытием.
Порог 85 % проверяется, при недоборе скрипт завершается с кодом 1.
"""
import glob
import html
import os
import re
import shlex
import shutil
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
OBJ = os.path.join(ROOT, 'build', 'coverage_obj')
OUT = os.path.join(ROOT, 'build', 'coverage')
THRESHOLD = 85.0
CXX = shlex.split(os.environ.get('CXX', 'g++'))
GCOV = shlex.split(os.environ.get('GCOV', 'gcov'))

# main.cpp — точка входа, консольная логика проверяется через app.cpp.
SOURCES = sorted(p for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True)
                 if os.path.basename(p) != 'main.cpp')
TESTS = sorted(glob.glob(os.path.join(ROOT, 'tests', 'test_*.cpp')) +
               [os.path.join(ROOT, 'tests', 'bench.cpp'),
                os.path.join(ROOT, 'tests', 'catch_amalgamated.cpp')])
FLAGS = ['-std=c++17', '-O0', '-I', os.path.join(ROOT, 'src'),
         '-I', os.path.join(ROOT, 'tests')]


def run(cmd, cwd=ROOT):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f'команда завершилась с ошибкой: {" ".join(cmd)}')
    return r.stdout


def build():
    if os.path.isdir(OBJ):
        shutil.rmtree(OBJ)
    os.makedirs(OBJ)
    objs = []
    for src in SOURCES + TESTS:
        obj = os.path.join(OBJ, os.path.splitext(os.path.basename(src))[0] + '.o')
        coverage_flags = ['--coverage'] if src in SOURCES else []
        run(CXX + FLAGS + coverage_flags + ['-c', src, '-o', obj])
        objs.append(obj)
    exe = os.path.join(OBJ, 'unit_tests')
    run(CXX + ['--coverage', '-o', exe] + objs)
    return exe


def collect():
    """Запускает gcov для каждого файла и возвращает {имя: [(номер, счётчик, текст)]}."""
    result = {}
    for src in SOURCES:
        base = os.path.basename(src)
        run(GCOV + ['-o', OBJ, src], cwd=OBJ)
        gcov_file = os.path.join(OBJ, base + '.gcov')
        lines = []
        with open(gcov_file, encoding='utf-8', errors='replace') as fh:
            for raw in fh:
                m = re.match(r'^\s*([^:]+):\s*(\d+):(.*)$', raw.rstrip('\n'))
                if not m:
                    continue
                count, number, text = m.group(1).strip(), int(m.group(2)), m.group(3)
                if number == 0:
                    continue
                lines.append((number, count, text))
        result[os.path.relpath(src, os.path.join(ROOT, 'src')).replace(os.sep, '/')] = lines
    return result


def stats(lines):
    # «38*» — строка выполнена, но не все ветви; для покрытия строк она считается выполненной
    coverable = [c for _, c, _ in lines if c != '-']
    executed = [c for c in coverable if c not in ('#####', '=====') and int(c.rstrip('*')) > 0]
    total = len(coverable)
    return len(executed), total, (100.0 * len(executed) / total if total else 100.0)


def write_html(data):
    if os.path.isdir(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT)
    total_exec = total_all = 0
    rows = []
    for name, lines in sorted(data.items()):
        ex, tot, pct = stats(lines)
        total_exec += ex
        total_all += tot
        page = os.path.basename(name).replace('.', '_') + '.html'
        rows.append((name, ex, tot, pct, page))
        body = []
        for number, count, text in lines:
            if count == '-':
                cls, shown = '', ''
            elif count in ('#####', '====='):
                cls, shown = 'miss', '0'
            else:
                cls, shown = 'hit', count.rstrip('*')
            body.append(f'<tr class="{cls}"><td class="n">{number}</td>'
                        f'<td class="c">{shown}</td><td><pre>{html.escape(text)}</pre></td></tr>')
        with open(os.path.join(OUT, page), 'w', encoding='utf-8') as fh:
            fh.write(PAGE_TMPL.format(css=CSS, title=html.escape(name), pct=f'{pct:.1f}', rows=''.join(body)))
    overall = 100.0 * total_exec / total_all if total_all else 100.0
    index_rows = ''.join(
        f'<tr><td><a href="{p}">{html.escape(n)}</a></td><td>{e}</td><td>{t}</td>'
        f'<td class="{"ok" if pc >= THRESHOLD else "bad"}">{pc:.1f} %</td></tr>'
        for n, e, t, pc, p in rows)
    with open(os.path.join(OUT, 'index.html'), 'w', encoding='utf-8') as fh:
        fh.write(INDEX_TMPL.format(css=CSS, overall=f'{overall:.1f}', threshold=THRESHOLD, rows=index_rows))
    return overall


CSS = """body{font-family:Segoe UI,Arial,sans-serif;margin:24px;color:#222}
table{border-collapse:collapse}td,th{padding:2px 8px;border-bottom:1px solid #eee;text-align:left}
td.n,td.c{color:#888;text-align:right;font-family:Consolas,monospace;font-size:12px}
pre{margin:0;font-family:Consolas,monospace;font-size:13px}
tr.hit{background:#e6f7e6}tr.miss{background:#fde3e3}td.ok{color:#1a7f1a;font-weight:bold}
td.bad{color:#b00020;font-weight:bold}"""

INDEX_TMPL = """<!DOCTYPE html><html lang="ru"><head><meta charset="utf-8"><title>Покрытие C++</title>
<style>{css}</style></head><body>
<h2>Покрытие тестами: C++ (ЛР3)</h2>
<p>Общее покрытие строк: <b>{overall} %</b> (порог {threshold} %)</p>
<table><tr><th>Файл</th><th>Выполнено строк</th><th>Исполняемых строк</th><th>Покрытие</th></tr>
{rows}</table></body></html>"""

PAGE_TMPL = """<!DOCTYPE html><html lang="ru"><head><meta charset="utf-8"><title>{title}</title>
<style>{css}</style></head><body>
<p><a href="index.html">← к сводке</a></p>
<h3>{title} — {pct} %</h3>
<table>{rows}</table></body></html>"""


def main():
    exe = build()
    run([exe, '~[bench]'], cwd=OBJ)
    data = collect()
    overall = write_html(data)
    print(f'Покрытие строк C++: {overall:.1f} % (порог {THRESHOLD} %)')
    print(f'HTML-отчёт: {os.path.join(OUT, "index.html")}')
    if overall < THRESHOLD:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
