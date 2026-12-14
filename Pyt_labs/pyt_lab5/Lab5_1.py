import csv
import json
from pathlib import Path

input_path = input("Введите путь до нужно файла: \n")
file_path = Path(input_path.strip('"'))


def csv_to_json():
    employees = []
    try:
        with open(file_path, "r", encoding="UTF-8", newline="") as file:
            reader = list(csv.DictReader(file))
        for row in reader:
            employee = {
                "id": int(row["id"]),
                "name": row["name"],
                "age": int(row["age"]),
                "job": {
                    "position": row["position"],
                    "salary": int(row["salary"])
                },
                "remote": row["remote"].strip().lower() == "true"
            }
            employees.append(employee)
    except OSError:
        print(
            "Проверьте введённный путь!!!\n"
            "Проверьте, что путь включает в себя файл")

    with open("employees.json", "w", encoding="UTF-8") as f:
        json.dump(employees, f, indent=4, ensure_ascii=False)


def json_to_csv():
    with open("employees.json", "r", encoding="UTF-8") as f:
        employees = json.load(f)

    zagalovok = ["id", "name", "age", "position", "salary", "remote"]

    with open("employees_restored.csv", "w", encoding="UTF-8",
              newline='') as f:
        writer = csv.DictWriter(f, fieldnames=zagalovok)
        writer.writeheader()
        for employee in employees:
            writer.writerow({
                "id": str(employee["id"]),
                "name": employee["name"],
                "age": str(employee["age"]),
                "position": employee["job"]["position"],
                "salary": str(employee["job"]["salary"]),
                "remote": "true" if employee["remote"] else "false"
            })


csv_to_json()
json_to_csv()


def csv_is_correct():
    with open("employees.csv", "r", encoding="UTF-8") as file1:
        with open("employees_restored.csv", "r", encoding="UTF-8") as file2:
            rows1 = list(csv.reader(file1))
            rows2 = list(csv.reader(file2))
    return rows1 == rows2


print(csv_is_correct())
