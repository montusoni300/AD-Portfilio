"""Command-line To-Do app that saves tasks in a JSON file."""
import json
from pathlib import Path

FILE = Path("tasks.json")


def load():
    return json.loads(FILE.read_text()) if FILE.exists() else []


def save(tasks):
    FILE.write_text(json.dumps(tasks, indent=2))


def show(tasks):
    if not tasks:
        print("No tasks yet.")
    for i, t in enumerate(tasks, 1):
        mark = "x" if t["done"] else " "
        print(f"{i}. [{mark}] {t['title']}")


def main():
    tasks = load()
    while True:
        cmd = input("\n(a)dd  (d)one  (r)emove  (l)ist  (q)uit > ").strip().lower()
        if cmd == "a":
            tasks.append({"title": input("Task: "), "done": False})
        elif cmd == "d":
            show(tasks)
            tasks[int(input("Task number: ")) - 1]["done"] = True
        elif cmd == "r":
            show(tasks)
            tasks.pop(int(input("Task number: ")) - 1)
        elif cmd == "l":
            show(tasks)
        elif cmd == "q":
            break
        save(tasks)


if __name__ == "__main__":
    main()
