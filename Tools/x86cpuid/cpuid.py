import xml.etree.ElementTree as ET
import argparse
import time
import os

from te import Parse


class Value:
    def __init__(self, id: int, name: str, desc: str):
        self.id = id
        self.name = name
        self.desc = desc


class Field:
    def __init__(
        self,
        name: str,
        start: int,
        bits: int,
        type: str,
        desc: str,
        values: list[Value],
    ):
        self.name = name
        self.start = start
        self.bits = bits
        self.type = type
        self.desc = desc
        self.values = values


class Reg:
    def __init__(self, desc: str):
        self.desc = desc
        self.fields: list[Field] = []


class Subleaf:
    def __init__(self, id: int, lastID: int, name: str, desc: str):
        self.id = id
        self.lastID = lastID
        self.name = name
        self.desc = desc

        self.eax: Reg = None
        self.ebx: Reg = None
        self.ecx: Reg = None
        self.edx: Reg = None


class Leaf:
    def __init__(self, id: int, name: str, desc: str):
        self.id = id
        self.name = name
        self.desc = desc
        self.subleafs: list[Subleaf] = []


class StringField:
    def __init__(self, cpuid: int, subleaf: int, name: str):
        self.cpuid = cpuid
        self.subleaf = subleaf
        self.name = name


class String:
    def __init__(self, name: str, fields: list[StringField]):
        self.name = name
        self.fields = fields


class Database:
    def __init__(self, leafs: list[Leaf], strings: list[String]):
        self.leafs = leafs
        self.strings = strings


def ParseDatabase(databaseFile: str) -> Database:
    tree = ET.parse(databaseFile)
    root = tree.getroot()

    leafs: list[Leaf] = []
    strings: list[String] = []
    for leaf in root.findall("leafs/leaf"):
        leafID = int(leaf.get("id", "-0x1"), 16)
        leafName = leaf.get("name", "")
        leafDesc = leaf.find("desc")
        if leafDesc == None:
            leafDesc = ""
        else:
            leafDesc = leafDesc.text

        outLeaf = Leaf(leafID, leafName, leafDesc)
        leafs.append(outLeaf)

        for subleaf in leaf.findall("subleaf"):
            subleafID = int(subleaf.get("id", "-0x1"), 16)
            subleafLastID = int(subleaf.get("last", "-0x1"), 16)
            if subleafLastID < 0:
                subleafLastID = subleafID
            subleafName = subleaf.get("name", "")
            subleafDesc = subleaf.find("desc")
            if subleafDesc == None:
                subleafDesc = ""
            else:
                subleafDesc = subleafDesc.text

            outSubleaf = Subleaf(subleafID, subleafLastID, subleafName, subleafDesc)
            outLeaf.subleafs.append(outSubleaf)

            curReserved = 0
            for reg in ["eax", "ebx", "ecx", "edx"]:
                regDesc = subleaf.find(reg).get("desc", "")
                orderedFields = sorted(
                    [field for field in subleaf.findall(f"{reg}/field")],
                    key=lambda field: int(field.get("start", "0")),
                )

                outReg = Reg(regDesc)
                match reg:
                    case "eax":
                        outSubleaf.eax = outReg
                    case "ebx":
                        outSubleaf.ebx = outReg
                    case "ecx":
                        outSubleaf.ecx = outReg
                    case "edx":
                        outSubleaf.edx = outReg

                curBit = 0
                for field in orderedFields:
                    fieldStart = int(field.get("start", "-1"))
                    fieldBits = int(field.get("bits", "-1"))
                    fieldType = field.get("type", "int")
                    fieldDesc = field.get("desc", "")
                    if fieldStart > curBit:
                        outReg.fields.append(
                            Field(
                                f"RESERVED_{curReserved}",
                                start=curBit,
                                bits=fieldStart - curBit,
                                type="reserved",
                                desc="",
                                values=[],
                            )
                        )
                        curReserved += 1
                    values: list[Value] = []
                    for value in field.findall("value"):
                        valueID = int(value.get("id", "-0x1"), 16)
                        valueName = value.get("name", "")
                        valueDesc = value.get("desc", "")
                        values.append(Value(valueID, valueName, valueDesc))
                    outReg.fields.append(
                        Field(
                            field.get("name", ""),
                            fieldStart,
                            fieldBits,
                            fieldType,
                            fieldDesc,
                            values,
                        )
                    )
                    curBit = fieldStart + fieldBits
                if curBit < 32:
                    outReg.fields.append(
                        Field(
                            f"RESERVED_{curReserved}",
                            start=curBit,
                            bits=32 - curBit,
                            type="reserved",
                            desc="",
                            values=[],
                        )
                    )
                    curReserved += 1
    for string in root.findall("strings/string"):
        stringName = string.get("name", "")
        stringFields: list[StringField] = []
        for field in string.findall("field"):
            fieldCpuid = int(field.get("cpuid", "-0x1"), 16)
            fieldSubleaf = int(field.get("subleaf", "-0x1"), 16)
            fieldName = field.get("name", "")
            stringFields.append(StringField(fieldCpuid, fieldSubleaf, fieldName))
        strings.append(String(stringName, stringFields))
    return Database(leafs, strings)


def main(args):
    database = ParseDatabase(args.database)

    with open(args.input_template, "r") as ifile:
        template = Parse(ifile.read(), args.input_template)
        if args.compiled:
            result = template.renderCompiled(
                {"leafs": database.leafs, "strings": database.strings}
            )
        else:
            result = template.render(
                {"leafs": database.leafs, "strings": database.strings}
            )
    os.makedirs(os.path.dirname(args.output), exist_ok=True)
    with open(args.output, "w") as ofile:
        ofile.write(result)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="x86cpuid", description="Generate x86 cpuid headers and source files"
    )
    parser.add_argument(
        "--database",
        type=str,
        default="cpuids.xml",
        help="Filepath to cpuids.xml database",
    )
    parser.add_argument(
        "--compiled",
        action="store_true",
        default=False,
        help="Compile template to python code and run",
    )
    parser.add_argument("--output", type=str, help="Output filepath")
    parser.add_argument("input_template", type=str, help="Input template filepath")
    main(parser.parse_args())
