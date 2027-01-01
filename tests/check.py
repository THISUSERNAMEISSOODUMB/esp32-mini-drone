"""Run the browser and ESP32 mixer on the same inputs. Requires Node and g++."""
from pathlib import Path
from itertools import product
import json
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
cases = list(product([0, 1, 9, 19, 20, 21, 50, 99, 100],
                     *[[-100, -61, -1, 0, 1, 61, 100]] * 3))
examples = {
    (0, 100, -100, 70): [0, 0, 0, 0],
    (50, 0, 0, 0): [50, 50, 50, 50],
    (52, 0, 0, 75): [67, 37, 37, 67],
    (52, 0, 80, 0): [36, 36, 68, 68],
    (52, -70, 0, 0): [38, 66, 38, 66],
}
cases.extend(examples)
browser = (root / 'index.html').read_text(encoding='utf-8')
start = browser.index('function mix(')
js = browser[start:browser.index('\n}', start)+2]
clamp = next(line for line in browser.splitlines() if line.startswith('const clamp ='))
run_js = """
const data = JSON.parse(require("fs").readFileSync(0,"utf8"));
console.log(JSON.stringify(data.map(([t,y,p,r]) => mix({t,y,p,r}))));
"""
web = json.loads(subprocess.check_output(
    ['node', '-e', clamp + '\n' + js + '\n' + run_js],
    input=json.dumps(cases), text=True))

cpp = r"""
#include "Mixer.h"
#include <iostream>
int main() {
  Sticks s{};
  while (std::cin >> s.throttle >> s.yaw >> s.pitch >> s.roll) {
    auto m = mix(s);
    std::cout << m.m1 << ' ' << m.m2 << ' ' << m.m3 << ' ' << m.m4 << '\n';
  }
}
"""
invalid = [(-1, 0, 0, 0), (101, 0, 0, 0), (52, 101, 0, 0),
           (60, 30, -101, 0), (30, -20, 10, -101)]
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'check'
    subprocess.run(['g++', '-std=c++11', '-Wall', '-Wextra', '-Werror', '-I',
                    root/'firmware/MiniDrone', '-x', 'c++', '-', '-o', exe],
                   input=cpp, text=True, check=True)
    inputs = ''.join('%d %d %d %d\n' % s for s in cases + invalid)
    result = subprocess.check_output([exe], input=inputs, text=True)
board = [list(map(int, row.split())) for row in result.splitlines()]
assert len(cases) == len(web) == len(board)-len(invalid)
for s, w, b in zip(cases, web, board):
    assert w == b and all(0 <= n <= 100 for n in b), (s, w, b)
    if s in examples:
        assert b == examples[s], (s, b)
assert all(row == [0]*4 for row in board[len(cases):])
print(f'Passed {len(cases)} comparisons and {len(invalid)} invalid input checks.')
