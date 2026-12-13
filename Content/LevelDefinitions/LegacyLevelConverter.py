import win32clipboard
import types
win32clipboard.OpenClipboard()
data = win32clipboard.GetClipboardData()
win32clipboard.CloseClipboard()
import json


JsonData = json.loads(data)

new_game_data = {
    "value": {
        "objects": {}
    }
}

print(JsonData)

objects = JsonData["value"].get("objects", JsonData["value"].get("Objects", {}))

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

Str = json.dumps(new_game_data, indent=2)
print(Str)

# print(JsonData)

win32clipboard.OpenClipboard()
win32clipboard.EmptyClipboard()
win32clipboard.SetClipboardText(Str)
win32clipboard.CloseClipboard()