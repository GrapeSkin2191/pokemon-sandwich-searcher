from itertools import combinations_with_replacement
import json
import os

FILLING_COUNT = 35
CONDIMENT_COUNT = 23


if not os.path.exists("combinations"):
    os.makedirs("combinations")

fillings = []
for i in range(1, 7):
    fillings.extend(combinations_with_replacement(range(FILLING_COUNT), i))
print(len(fillings), flush=True)
with open("combinations/fillings.json", "w") as f:
    json.dump(fillings, f)

condiment = []
for i in range(3):
    condiment.extend(list(combinations_with_replacement(range(CONDIMENT_COUNT - 5), i)))
herba = list(
    combinations_with_replacement(range(CONDIMENT_COUNT - 5, CONDIMENT_COUNT), 2)
)
print(len(condiment), flush=True)
print(len(herba), flush=True)
combined = []
for x in condiment:
    for y in herba:
        combined.append(list(x) + list(y))
print(len(combined), flush=True)
with open("combinations/condiments.json", "w") as f:
    json.dump(combined, f)
