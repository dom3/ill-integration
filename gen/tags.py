import requests
import json
import datetime

url = "https://api.impossiblelevels.com/api/Tags"

headers = """
//_shit

#pragma once
#include <string>
#include <unordered_map>
"""

struct_template = """
struct Tag {
	int id;
	std::string name;
	bool inTitle;
	bool isAnnotation;
	bool isDifficulty;
	std::string description;
};
"""

tag_template = """
class Tags {
public:
    std::map<int, Tag> tags;
    void init() {
        _tags
    }
};
"""

tag_entry = """
        tags.emplace(_id, Tag({_id, "_name", _inTitle, _inAnnotation, _isDifficulty, "_description"}));
"""

if __name__ == '__main__':

    data = headers.replace("_shit", "Last generated {}".format(datetime.datetime.today()))

    data = data + "\n" + struct_template

    entries = ""
    
    tags = requests.get(url)
    for tag in tags.json():
        print(tag)
        id = tag["id"]
        name = tag["name"]
        inTitle = tag["inTitle"]
        isAnnotation = tag["isAnnotation"]
        isDifficulty = tag["isDifficulty"]
        description = tag["description"]

        # ehhh idk about this one
        luh_tag_entry = "" + tag_entry
        luh_tag_entry = luh_tag_entry.replace("_id", str(id));
        luh_tag_entry = luh_tag_entry.replace("_name", name);
        luh_tag_entry = luh_tag_entry.replace("_inTitle", str(inTitle).lower());
        luh_tag_entry = luh_tag_entry.replace("_inAnnotation", str(isAnnotation).lower());
        luh_tag_entry = luh_tag_entry.replace("_isDifficulty", str(isDifficulty).lower());
        luh_tag_entry = luh_tag_entry.replace("_description", description);

        entries = entries + luh_tag_entry
        entries = entries + "\n"
    tag_class = tag_template.replace("_tags", entries)
    data = data + "\n" + tag_class
    with open("Generated_Tags.hpp", "w") as f:
        f.write(data)
        print("wrote to Generated_Tags.hpp")