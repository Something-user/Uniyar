import json
import csv
from pathlib import Path

'''
cur_dir = Path.cwd()
output_path = cur_dir.parent / "datas\Lab5\data.json"
output_path.parent.mkdir(parents=True, exist_ok=True)
'''

input_path = input("Введите путь до файла с информацией о покупателях: \n")
file_path = Path(input_path.strip('"'))
while True:
    try:
        with open(file_path, "r", encoding="UTF-8") as f:
            customers = json.load(f)
            break
    except OSError:
        print("Проверьте введённный путь!!!\n"
              "Проверьте, что путь включает в себя файл")

input_path = input("Введите путь до файла с информацией о заказах: \n")
file_path = Path(input_path.strip('"'))
orders = list()
while True:
    try:
        with open("orders.csv", "r", encoding="UTF-8") as file:
            for row in csv.DictReader(file):
                orders.append(row)
            break
    except OSError:
        print("Проверьте введённный путь!!!\n"
              "Проверьте, что путь включает в себя файл")

data = {}
for row in customers:
    id = row["id"]
    data[id] = {"orders_quantity": 0,
                "orders_completed": 0}
    for order in orders:
        if id == int(order["customer_id"]):
            data[id]["orders_quantity"] += 1
            if order["status"].strip().lower() == "completed":
                data[id]["orders_completed"] += 1

with open("data.json", "w", encoding="UTF-8") as f:
    json.dump(data, f, indent=4)
