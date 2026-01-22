import os
from typing import Any


def mapString(source: str, mapping: dict[str, str]) -> str:
    output: list[str] = []
    for c in source:
        output.append(mapping.get(c, c))
    return "".join(output)


class Token:
    def __init__(
        self,
        filename: str,
        startLine: int,
        startColumn: int,
        endLine: int,
        endColumn: int,
        kind: str,
        value: str,
    ):
        self.filename = filename
        self.startLine = startLine
        self.startColumn = startColumn
        self.endLine = endLine
        self.endColumn = endColumn
        self.kind = kind
        self.value = value

    def __repr__(self):
        return f'Token({self.startLine}:{self.startColumn} -> {self.endLine}:{self.endColumn}, "{self.kind}", """{self.value}""")'


def Tokenize(source: str, filename: str) -> list[Token]:
    lines: list[list[Token]] = []
    curTokens: list[Token] = []
    curToken: list[str] = []
    curTokenColumn = 1

    line = 1
    lineStart = 0
    state = 0
    offset = 0
    while offset < len(source):
        c = source[offset]
        match state:
            case 0:  # Text
                if c == "{":
                    state = 1
                elif c == "\r":
                    pass
                elif c == "\n":
                    curToken.append(c)
                    if len(curToken) > 0:
                        curTokens.append(
                            Token(
                                filename,
                                line,
                                curTokenColumn,
                                line,
                                1 + offset - lineStart,
                                "text",
                                "".join(curToken),
                            )
                        )
                        curToken.clear()
                    if len(curTokens) > 0:
                        lines.append(curTokens)
                        curTokens = []
                    line += 1
                    lineStart = offset + 1
                    curTokenColumn = 1
                else:
                    curToken.append(c)
            case 1:  # Transition start
                if c == ":":
                    state = 2
                elif c == "{":
                    if len(curToken) > 0:
                        curTokens.append(
                            Token(
                                filename,
                                line,
                                curTokenColumn,
                                line,
                                offset - lineStart,
                                "text",
                                "".join(curToken),
                            )
                        )
                        curToken.clear()
                    curTokenColumn = 2 + offset - lineStart
                    state = 3
                elif c == "%":
                    if len(curToken) > 0:
                        curTokens.append(
                            Token(
                                filename,
                                line,
                                curTokenColumn,
                                line,
                                offset - lineStart,
                                "text",
                                "".join(curToken),
                            )
                        )
                        curToken.clear()
                    curTokenColumn = 2 + offset - lineStart
                    state = 4
                else:
                    curToken.append("{")
                    state = 0
                    continue
            case 2:  # Transition escape sequence
                if c == "{":
                    curToken.append("{{")
                    state = 0
                elif c == "%":
                    curToken.append("{%")
                    state = 0
                elif c == ":":
                    curToken.append("{:")
                    state = 0
                elif c == "\r":
                    raise Exception(
                        f"Invalid escape sequence {{: ends on a carriage return at {line}:{1 + offset - lineStart}"
                    )
                elif c == "\n":
                    raise Exception(
                        f"Invalid escape sequence {{: ends on a newline at {line}:{1 + offset - lineStart}"
                    )
                else:
                    raise Exception(
                        f"Invalid escape sequence {{:{c} at {line}:{1 + offset - lineStart}"
                    )
            case 3:  # Expression Node
                if c == "}":
                    state = 5
                elif c == "\r":
                    pass
                elif c == "\n":
                    raise Exception(
                        f"Expression node ends abrubtly on a newline at {line}:{1 + offset - lineStart}"
                    )
                else:
                    curToken.append(c)
            case 4:  # Statement Node
                if c == "%":
                    state = 7
                elif c == "\r":
                    pass
                elif c == "\n":
                    raise Exception(
                        f"Statement node ends abrubtly on a newline at {line}:{1 + offset - lineStart}"
                    )
                else:
                    curToken.append(c)
            case 5:  # Expression Node to Text
                if c == ":":
                    state = 6
                elif c == "}":
                    if len(curToken) > 0:
                        curTokens.append(
                            Token(
                                filename,
                                line,
                                curTokenColumn,
                                line,
                                offset - lineStart,
                                "expr",
                                "".join(curToken),
                            )
                        )
                        curToken.clear()
                    curTokenColumn = 2 + offset - lineStart
                    state = 0
                else:
                    curToken.append("}")
                    state = 3
                    continue
            case 6:  # Expression Node escape sequence
                if c == "}":
                    curToken.append("}}")
                    state = 3
                elif c == ":":
                    curToken.append("}:")
                    state = 3
                elif c == "\r":
                    raise Exception(
                        f"Invalid escape sequence }}: ends on a carriage return at {line}:{1 + offset - lineStart}"
                    )
                elif c == "\n":
                    raise Exception(
                        f"Invalid escape sequence }}: ends on a newline at {line}:{1 + offset - lineStart}"
                    )
                else:
                    raise Exception(
                        f"Invalid escape sequence }}:{c} at {line}:{1 + offset - lineStart}"
                    )
            case 7:  # Statement Node to Text
                if c == ":":
                    state = 8
                elif c == "}":
                    if len(curToken) > 0:
                        curTokens.append(
                            Token(
                                filename,
                                line,
                                curTokenColumn,
                                line,
                                offset - lineStart,
                                "stmt",
                                "".join(curToken),
                            )
                        )
                        curToken.clear()
                    curTokenColumn = 2 + offset - lineStart
                    state = 0
                else:
                    curToken.append("%")
                    state = 4
                    continue
            case 8:  # Statement Node escape sequence
                if c == "}":
                    curToken.append("%}")
                    state = 4
                elif c == ":":
                    curToken.append("%:")
                    state = 4
                elif c == "%":
                    curToken.append("%%")
                    state = 4
                elif c == "\r":
                    raise Exception(
                        f"Invalid escape sequence }}: ends on a carriage return at {line}:{1 + offset - lineStart}"
                    )
                elif c == "\n":
                    raise Exception(
                        f"Invalid escape sequence }}: ends on a newline at {line}:{1 + offset - lineStart}"
                    )
                else:
                    raise Exception(
                        f"Invalid escape sequence }}:{c} at {line}:{1 + offset - lineStart}"
                    )
        offset += 1

    if len(curToken) > 0:
        kind = ""
        match state:
            case 0:
                kind = "text"
            case 1:
                kind = "text"
            case 2:
                kind = "text"
            case 3:
                kind = "expr"
            case 4:
                kind = "stmt"
            case 5:
                kind = "expr"
            case 6:
                kind = "expr"
            case 7:
                kind = "stmt"
            case 8:
                kind = "stmt"
        curTokens.append(
            Token(
                filename,
                line,
                curTokenColumn,
                line,
                1 + offset - lineStart,
                kind,
                "".join(curToken),
            )
        )
    if len(curTokens) > 0:
        lines.append(curTokens)

    filteredTokens: list[Token] = []
    for line in lines:
        removeTextTokens = True
        nodeCount = 0
        for token in line:
            if token.kind == "text":
                for c in token.value:
                    if not c.isspace():
                        removeTextTokens = False
                        break
            elif token.kind == "expr":
                nodeCount += 1
            elif token.kind == "stmt":
                nodeCount += 1
            if nodeCount > 1:
                removeTextTokens = False
                break
            if not removeTextTokens:
                break
        if nodeCount == 0:
            removeTextTokens = False
        if removeTextTokens:
            line = filter(lambda token: token.kind != "text", line)
        filteredTokens.extend(line)

    collapsedTokens: list[Token] = []
    prevToken: Token = None
    for token in filteredTokens:
        if prevToken == None:
            prevToken = token
            collapsedTokens.append(prevToken)
        elif token.kind == "text" and prevToken.kind == "text":
            prevToken.value += token.value
            prevToken.endLine = token.endLine
            prevToken.endColumn = token.endColumn
        else:
            prevToken = token
            collapsedTokens.append(prevToken)
    return collapsedTokens


def TokenizeStatement(token: Token, source: str) -> tuple[str, list[str], str]:
    source = source.lstrip()
    kindEnd = source.find(" ")
    if kindEnd < 0:
        return source.rstrip(), [], ""

    kind = source[:kindEnd]
    match kind:
        case "var":
            varlist: list[str] = []
            varlistEnd = source.find("=", kindEnd)
            offset = kindEnd
            while offset < varlistEnd:
                varEnd = source.find(",", offset, varlistEnd)
                if varEnd < 0:
                    varlist.append(source[offset + 1 : varlistEnd].strip())
                    break
                varlist.append(source[offset + 1 : varEnd].strip())
                offset = varEnd + 1
            return "var", varlist, source[varlistEnd + 2 :].strip()
        case "for":
            varlist: list[str] = []
            varlistEnd = source.find(" in ", kindEnd)
            offset = kindEnd
            while offset < varlistEnd:
                varEnd = source.find(",", offset, varlistEnd)
                if varEnd < 0:
                    varlist.append(source[offset + 1 : varlistEnd].strip())
                    break
                varlist.append(source[offset + 1 : varEnd].strip())
                offset = varEnd + 1
            return "for", varlist, source[varlistEnd + 4 :].strip()
        case "endfor":
            return "endfor", [], ""
        case "if":
            return "if", [], source[kindEnd:].strip()
        case "elif":
            return "elif", [], source[kindEnd:].strip()
        case "else":
            return "else", [], source[kindEnd:].strip()
        case "endif":
            return "endif", [], ""
        case "module":
            return "module", [], source[kindEnd:].strip()
        case "include":
            return "include", [], source[kindEnd:].strip()
        case "macro":
            macroNameStart = kindEnd
            while macroNameStart < len(source) and source[macroNameStart].isspace():
                macroNameStart += 1
            if macroNameStart >= len(source):
                raise Exception(
                    f"Expected macro name at {token.endLine}:{token.endColumn}"
                )
            varlist: list[str] = []
            varlistStart = source.find(" ", macroNameStart)
            offset = varlistStart
            while offset < len(source):
                varEnd = source.find(",", offset)
                if varEnd < 0:
                    varlist.append(source[offset + 1 :].strip())
                    break
                varlist.append(source[offset + 1 : varEnd].strip())
                offset = varEnd + 1
            return "macro", varlist, source[macroNameStart:varlistStart].strip()
        case "endmacro":
            return "endmacro", [], ""
        case _:
            raise Exception(
                f"Unknown statement kind '{kind}' found at {token.startLine}:{token.startColumn}"
            )


class Node:
    def __init__(self, token: Token):
        self.token = token
        self.parent: Node | None = None

    def render(self, globals: dict[str, Any], locals: dict[str, object]) -> str:
        return ""

    def compile(self) -> str:
        return ""

    def __repr__(self):
        return "Node?"


class TextNode(Node):
    def __init__(self, token: Token, text: str):
        super().__init__(token)
        self.text = text

    def render(self, globals, locals):
        return self.text

    def compile(self) -> str:
        return f'output.append("{mapString(self.text, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}")'

    def __repr__(self):
        return f'TextNode("{mapString(self.text, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}")'


class ExprNode(Node):
    def __init__(self, token: Token, expression: str):
        super().__init__(token)
        self.expression = expression
        self.expressionCode = compile(self.expression, filename="<string>", mode="eval")

    def render(self, globals, locals):
        try:
            return str(eval(self.expressionCode, globals=globals, locals=locals))
        except Exception as e:
            print(
                f"Error {self.token.filename}({self.token.startLine}:{self.token.endLine}): {e}"
            )
            return ""

    def compile(self) -> str:
        return f"output.append(str({self.expression}))"

    def __repr__(self):
        return f'ExprNode("{mapString(self.expression, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}")'


class VarNode(Node):
    def __init__(self, token: Token, varlist: list[str], expression: str):
        super().__init__(token)
        self.varlist = varlist
        self.expression = expression
        self.expressionCode = compile(self.expression, filename="<string>", mode="eval")

    def render(self, globals, locals):
        try:
            result = eval(self.expressionCode, globals=globals, locals=locals)
            if len(self.varlist) > 1:
                lst = list(result)
                if len(lst) < len(self.varlist):
                    raise RuntimeError(
                        f"Expression '{self.expression}' does not resolve to {len(self.varlist)} values, only {len(lst)} values"
                    )
                for i, varname in enumerate(self.varlist):
                    locals[varname] = lst[i]
            else:
                locals[self.varlist[0]] = result
            return ""
        except Exception as e:
            print(
                f"Error {self.token.filename}({self.token.startLine}:{self.token.endLine}): {e}"
            )
            return ""

    def compile(self) -> str:
        return f'{", ".join(self.varlist)} = {self.expression}'

    def __repr__(self):
        return f'VarNode({", ".join(self.varlist)} = "{mapString(self.expression, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}")'


class BlockNode(Node):
    def __init__(self, token: Token, kind: str = "root"):
        super().__init__(token)
        self.kind = kind
        self.children: list[Node] = []

    def add(self, child: Node):
        child.parent = self
        self.children.append(child)

    def render(self, globals: dict[str, Any], locals: dict[str, object]) -> str:
        try:
            localsCopy = locals.copy()
            output: list[str] = []
            for child in self.children:
                output.append(child.render(globals, localsCopy))
            return "".join(output)
        except Exception as e:
            print(
                f"Error {self.token.filename}({self.token.startLine}:{self.token.endLine}): {e}"
            )
            return ""

    def compile(self) -> str:
        output: list[str] = []
        if self.kind == "root":
            output.append("output: list[str] = []\n")
        for child in self.children:
            if len(output) > 0:
                output.append("\n")
            output.append(child.compile())
        if self.kind == "root":
            output.append('\nreturn "".join(output)')
            return (
                f"def render() -> str:\n    {"".join(output).replace("\n", "\n    ")}"
            )
        return "".join(output)

    def kind_repr(self) -> str:
        return self.kind

    def __repr__(self):
        out: list[str] = [f"BlockNode({self.kind_repr()}) {{"]
        for child in self.children:
            out.append("\n  ")
            out.append(repr(child).replace("\n", "\n  "))
            out.append(",")
        out.append("\n}")
        return "".join(out)


class ForNode(BlockNode):
    def __init__(self, token: Token, varlist: list[str], expression: str):
        super().__init__(token, "for")
        self.varlist = varlist
        self.expression = expression
        self.expressionCode = compile(self.expression, filename="<string>", mode="eval")

    def render(self, globals, locals):
        try:
            iterable = eval(self.expressionCode, globals=globals, locals=locals)
            localsCopy = locals.copy()

            output: list[str] = []
            for value in iterable:
                if len(self.varlist) > 1:
                    lst = list(value)
                    if len(lst) < len(self.varlist):
                        raise RuntimeError(
                            f"Expression '{self.expression}' does not resolve to {len(self.varlist)} values, only {len(lst)} values for one or more elements"
                        )
                    for i, varname in enumerate(self.varlist):
                        localsCopy[varname] = lst[i]
                else:
                    localsCopy[self.varlist[0]] = value
                output.append(super().render(globals, localsCopy))
            return "".join(output)
        except Exception as e:
            print(
                f"Error {self.token.filename}({self.token.startLine}:{self.token.startColumn}): {e}"
            )
            return ""

    def compile(self) -> str:
        return f'for {", ".join(self.varlist)} in {self.expression}:\n    {super().compile().replace("\n", "\n    ")}\n'

    def kind_repr(self):
        return f'for {", ".join(self.varlist)} in "{mapString(self.expression, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}"'


class BranchesNode(Node): ...


class BranchNode(BlockNode):
    def __init__(self, token: Token, kind: str, expression: str):
        super().__init__(token, kind)
        self.expression = expression
        self.expressionCode = compile(self.expression, filename="<string>", mode="eval")

    def kind_repr(self):
        return f'{self.kind} "{mapString(self.expression, {
            "\\": "\\\\",
            "\t": "\\t",
            "\r": "\\r",
            "\n": "\\n",
            '"': '\\"',
        })}"'

    def compile(self) -> str:
        if self.kind == "else":
            return f'else:\n    {super().compile().replace("\n", "\n    ")}'
        return f'{self.kind} {self.expression}:\n    {super().compile().replace("\n", "\n    ")}'


class BranchesNode(Node):
    def __init__(self, token: Token):
        super().__init__(token)
        self.branches: list[BranchNode] = []

    def add(self, branch: BranchNode):
        branch.parent = self
        self.branches.append(branch)

    def render(self, globals, locals):
        try:
            for branch in self.branches:
                result = bool(
                    eval(branch.expressionCode, globals=globals, locals=locals)
                )
                if result:
                    return branch.render(globals, locals)
            return ""
        except Exception as e:
            print(
                f"Error {self.token.filename}({self.token.startLine}:{self.token.endLine}): {e}"
            )
            return ""

    def compile(self):
        output: list[str] = []
        for branch in self.branches:
            if len(output) > 0:
                output.append("\n")
            output.append(branch.compile())
        output.append("\n")
        return "".join(output)

    def __repr__(self):
        out: list[str] = [f"BranchesNode {{"]
        for branch in self.branches:
            out.append("\n  ")
            out.append(repr(branch).replace("\n", "\n  "))
            out.append(",")
        out.append("\n}")
        return "".join(out)


class Template: ...


class ModuleNode(Node):
    def __init__(self, token: Token, template: Template):
        super().__init__(token)
        self.template = template

    def render(self, globals, locals):
        globalsCopy = globals.copy()
        globalsCopy.update(locals)
        return self.template.render(globalsCopy)

    def compile(self):
        return ""

    def __repr__(self):
        return f'ModuleNode("{self.template.filename}")'


class MacroNode(BlockNode):
    def __init__(self, token: Token, name: str, varlist: list[str]):
        super().__init__(token, "macro")
        self.name = name
        self.varlist = varlist

    def render(self, globals, locals):
        def macroCallback(*args) -> str:
            if len(args) < len(self.varlist):
                raise RuntimeError(
                    f"Macro invocation does not resolve to {len(self.varlist)} values, only {len(args)} values"
                )
            for i, varname in enumerate(self.varlist):
                locals[varname] = args[i]
            return super(MacroNode, self).render(globals, locals)

        locals[self.name] = macroCallback
        return ""


class Template:
    def __init__(self, filename: str):
        self.filename = filename
        self.root = BlockNode(None)

    def render(self, globals: dict[str, Any]) -> str:
        return self.root.render(globals=globals, locals={})

    def renderCompiled(self, globals: dict[str, Any]) -> str:
        globalsCopy = globals.copy()
        locals: dict[str, object] = {}
        exec(
            compile(self.root.compile(), "<string>", mode="exec"),
            globals=globalsCopy,
            locals=locals,
        )
        return eval("render()", globals=globalsCopy, locals=locals)


def HandleTokens(template: Template, tokens: list[Token], blockStack: list[BlockNode]):
    for token in tokens:
        match token.kind:
            case "text":
                blockStack[-1].add(TextNode(token, token.value))
            case "expr":
                blockStack[-1].add(ExprNode(token, token.value.strip()))
            case "stmt":
                stmtKind, varlist, expression = TokenizeStatement(token, token.value)
                match stmtKind:
                    case "var":
                        node = VarNode(token, varlist, expression)
                        blockStack[-1].add(node)
                    case "for":
                        node = ForNode(token, varlist, expression)
                        blockStack[-1].add(node)
                        blockStack.append(node)
                    case "endfor":
                        found = False
                        while len(blockStack) > 1:
                            top = blockStack.pop()
                            if top.kind == "for":
                                found = True
                                break
                            print(
                                f"Expected to close {top.kind} found at {top.token.startLine}:{top.token.startColumn} prior to endfor found at {token.startLine}:{token.startColumn}"
                            )
                        if not found:
                            raise Exception("Expected prior for statement")
                    case "if":
                        branchesNode = BranchesNode(token)
                        blockStack[-1].add(branchesNode)

                        node = BranchNode(token, "if", expression)
                        branchesNode.add(node)
                        blockStack.append(node)
                    case "elif":
                        found = False
                        while len(blockStack) > 1:
                            top = blockStack.pop()
                            if top.kind == "if" or top.kind == "elif":
                                found = True
                                break
                            elif top.kind == "else":
                                print(
                                    f"Placing elif found at {token.startLine}:{token.startColumn} after else found at {top.token.startLine}:{top.token.startColumn} results in no useful effect"
                                )
                                found = True
                                break
                            print(
                                f"Expected to close {top.kind} found at {top.token.startLine}:{top.token.startColumn} prior to elif found at {token.startLine}:{token.startColumn}"
                            )
                        if not found:
                            raise Exception("Expected prior if or elif statement")
                        branchesNode: BranchesNode = top.parent

                        node = BranchNode(token, "elif", expression)
                        branchesNode.add(node)
                        blockStack.append(node)
                    case "else":
                        found = False
                        while len(blockStack) > 1:
                            top = blockStack.pop()
                            if top.kind == "if" or top.kind == "elif":
                                found = True
                                break
                            elif top.kind == "else":
                                print(
                                    f"Placing else found at {token.startLine}:{token.startColumn} after else found at {top.token.startLine}:{top.token.startColumn} results in no useful effect"
                                )
                                found = True
                                break
                            print(
                                f"Expected to close {top.kind} found at {top.token.startLine}:{top.token.startColumn} prior to elif found at {token.startLine}:{token.startColumn}"
                            )
                        if not found:
                            raise Exception("Expected prior if or elif statement")
                        branchesNode: BranchesNode = top.parent

                        node = BranchNode(token, "else", "True")
                        branchesNode.add(node)
                        blockStack.append(node)
                    case "endif":
                        found = False
                        while len(blockStack) > 1:
                            top = blockStack.pop()
                            if (
                                top.kind == "if"
                                or top.kind == "elif"
                                or top.kind == "else"
                            ):
                                found = True
                                break
                            print(
                                f"Expected to close {top.kind} found at {top.token.startLine}:{top.token.startColumn} prior to endif found at {token.startLine}:{token.startColumn}"
                            )
                        if not found:
                            raise Exception("Expected prior if, elif or else statement")
                    case "module":
                        moduleFilename = os.path.join(
                            os.path.dirname(template.filename), expression
                        )
                        try:
                            with open(moduleFilename, "r") as ifile:
                                blockStack[-1].add(
                                    ModuleNode(
                                        token, Parse(ifile.read(), moduleFilename)
                                    )
                                )
                        except:
                            raise
                    case "include":
                        includeFilename = os.path.join(
                            os.path.dirname(template.filename), expression
                        )
                        try:
                            with open(includeFilename, "r") as ifile:
                                HandleTokens(
                                    template,
                                    Tokenize(ifile.read(), includeFilename),
                                    blockStack,
                                )
                        except:
                            raise
                    case "macro":
                        node = MacroNode(token, expression, varlist)
                        blockStack[-1].add(node)
                        blockStack.append(node)
                    case "endmacro":
                        found = False
                        while len(blockStack) > 1:
                            top = blockStack.pop()
                            if top.kind == "macro":
                                found = True
                                break
                            print(
                                f"Expected to close {top.kind} found at {top.token.startLine}:{top.token.startColumn} prior to endmacro found at {token.startLine}:{token.startColumn}"
                            )
                        if not found:
                            raise Exception("Expected prior macro statement")


def Parse(source: str, filename: str) -> Template:
    blockStack: list[BlockNode] = []

    template = Template(filename)
    root = template.root
    blockStack.append(root)

    tokens = Tokenize(source, filename)
    HandleTokens(template, tokens, blockStack)

    return template
