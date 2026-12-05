#!/usr/bin/env python3

# Testing suite generation was done using the help of AI
"""Compile and verify the USER'S C code; do not substitute another graph implementation."""
from pathlib import Path
import os
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'src'
TEST = ROOT / 'tests'
BUILD = ROOT / 'build-tests'
BUILD.mkdir(exist_ok=True)
CC = os.environ.get('CC', 'gcc')
FLAGS = ['-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-g']
if os.environ.get('SANITIZE') == '1':
    FLAGS += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer']

SOURCES = {
    'graph': ['graph.c'],
    'bfs': ['graph.c', 'queue.c', 'bfs.c'],
    'dfs': ['graph.c', 'stack.c', 'dfs.c'],
    'dijkstra': ['graph.c', 'dijkstra.c'],
    'privacy': ['graph.c', 'privacy.c'],
    'regression': ['graph.c', 'queue.c', 'stack.c', 'bfs.c', 'dfs.c', 'dijkstra.c', 'privacy.c'],
}

def section(output, name):
    found = re.search(r'^\[' + re.escape(name) + r'\]\s*$', output, flags=re.M)
    if not found:
        raise AssertionError(f'Missing section [{name}]')
    tail = output[found.end():]
    end = re.search(r'^\[[A-Z_]+\]\s*$', tail, flags=re.M)
    return tail[:end.start()] if end else tail

def require(text, needle):
    if needle.lower() not in text.lower():
        raise AssertionError(f'Expected {needle!r} in:\n{text}')

def check_dijkstra(output):
    for title, parts in {
        'DIJKSTRA_BASELINE':['Minimum cost from 0 to 5: 9','Shortest path: 0 -> 1 -> 2 -> 5'],
        'DIJKSTRA_UNREACHABLE':['No path exists from 0 to 5'],
        'DIJKSTRA_ALTERNATIVE':['Minimum cost from 0 to 5: 7','Shortest path: 0 -> 1 -> 4 -> 5'],
        'DIJKSTRA_ZERO_COST':['Minimum cost from 0 to 5: 0','Shortest path: 0 -> 5'],
        'DIJKSTRA_SOURCE_EQUALS_TARGET':['Minimum cost from 0 to 0: 0','Shortest path: 0'],
        'DIJKSTRA_INVALID_NODE':['Invalid vertex'],
    }.items():
        sec = section(output,title)
        for p in parts: require(sec,p)

def check_dfs(output):
    require(section(output,'DFS_NORMAL'),'No disclosure path found')
    require(section(output,'DFS_ATTACK'),'Disclosure path: 0 -> 1 -> 2 -> 7')

def check_regression(output):
    require(section(output, 'DIJKSTRA_INT_MAX'), 'Minimum cost from 0 to 1: 2147483647')

checks = {'dfs':check_dfs, 'dijkstra':check_dijkstra, 'regression':check_regression}
failed = 0
for name, sources in SOURCES.items():
    cmd = [CC, *FLAGS, str(TEST / ('test_' + name + '.c')),
           *[str(SRC / item) for item in sources], '-o', str(BUILD / ('test_' + name))]
    result = subprocess.run(cmd, text=True, capture_output=True)
    if result.returncode:
        print(f'FAIL {name} (compile)\n{result.stdout}{result.stderr}')
        failed += 1
        continue
    result = subprocess.run([str(BUILD / ('test_' + name))], text=True, capture_output=True)
    try:
        if result.returncode:
            raise AssertionError(f'program exited {result.returncode}')
        if name in checks: checks[name](result.stdout)
        print(f'PASS {name}')
    except AssertionError as exc:
        print(f'FAIL {name}: {exc}\n{result.stdout}{result.stderr}')
        failed += 1
print(f'\n{len(SOURCES)-failed}/{len(SOURCES)} test modules passed')
sys.exit(1 if failed else 0)
