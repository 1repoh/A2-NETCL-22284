import os
import json

def convert_and_replace(file_path):
    with open(file_path, 'r') as file:
        data = json.load(file)

    new_game_data = {
        "value": {
            "objects": {}
        }
    }

    objects = data["value"].get("objects", data["value"].get("Objects", {}))

    if isinstance(objects, list):
        new_objects = {}
        for item in objects:
            obj_id = item["value"]["idx"]
            new_objects[obj_id] = item
        objects = new_objects

    for key, value in objects.items():
        if "components" in value["value"]:
            if isinstance(value["value"]["components"], list):
                new_components = {}
                for component in value["value"]["components"]:

                    print(component)
                    script_name = component["script"] if "script" in component else component["Script"]
                    new_components[script_name] = component

                value["value"]["components"] = new_components

        if "references" in value["value"]:
            if isinstance(value["value"]["references"], list):
                new_references = {}
                for reference in value["value"]["references"]:
                    new_references[reference["idx"]] = reference
                value["value"]["references"] = new_references

        new_game_data["value"]["objects"][key] = value

    str_data = json.dumps(new_game_data, indent=2)

    with open(file_path, 'w') as file:
        file.write(str_data)

    return str_data

# Get the directory of the current Python script
script_directory = os.path.dirname(__file__)
folder_path = script_directory

for filename in os.listdir(folder_path):
    if filename.endswith(".json"):
        file_path = os.path.join(folder_path, filename)
        converted_data = convert_and_replace(file_path)
        print(f"Converted and replaced contents of {filename}")
