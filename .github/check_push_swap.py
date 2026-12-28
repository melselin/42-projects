"""Runs push_swap on random numbers, replays its moves and checks that the result is sorted."""
import random
import subprocess

numbers = random.sample(range(-5000, 5000), 100)
moves = subprocess.run(["./c/push_swap/push_swap", *map(str, numbers)], capture_output=True, text=True, check=False).stdout.split()
a, b = list(numbers), []


def swap(s):
    s[:2] = s[1::-1]


def up(s):
    s.append(s.pop(0))


def down(s):
    s.insert(0, s.pop())


ops = {
    "sa": lambda: swap(a), "sb": lambda: swap(b), "ss": lambda: (swap(a), swap(b)),
    "pa": lambda: a.insert(0, b.pop(0)), "pb": lambda: b.insert(0, a.pop(0)),
    "ra": lambda: up(a), "rb": lambda: up(b), "rr": lambda: (up(a), up(b)),
    "rra": lambda: down(a), "rrb": lambda: down(b), "rrr": lambda: (down(a), down(b)),
}
for move in moves:
    ops[move]()
assert a == sorted(numbers) and not b, "not sorted"
print(f"100 numbers sorted in {len(moves)} moves")
