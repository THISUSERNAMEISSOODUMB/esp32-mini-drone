"""Bundle the same offline controller into the Arduino sketch, without npm."""
from pathlib import Path

root = Path(__file__).resolve().parent
page = (root / "index.html").read_text(encoding="utf-8")
assert page.count('data-board="no"') == 1 and ')BOARD"' not in page
page = page.replace('data-board="no"', 'data-board="yes"')
path = root / "firmware/MiniDrone/Page.h"
path.write_text('static const char PAGE[] PROGMEM = R"BOARD(' + page + ')BOARD";\n',
                encoding="utf-8")
print("Packed", path.name)
