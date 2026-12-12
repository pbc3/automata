import lldb

class VectorProvider:
    def __init__(self, valobj, internal_dict):
        self.valobj = valobj
        self.update()

    def update(self):
        self.start = None
        self.count = 0

        layout = self.valobj.GetChildMemberWithName("__layout_")
        if not layout.IsValid():
            return

        begin = layout.GetChildMemberWithName("__begin_")
        end = layout.GetChildMemberWithName("__end_")

        if not begin.IsValid() or not end.IsValid():
            return

        start_addr = begin.GetValueAsUnsigned()
        end_addr = end.GetValueAsUnsigned()

        element_type = self.valobj.GetType().GetTemplateArgumentType(0)
        element_size = element_type.GetByteSize()

        if not element_size or end_addr < start_addr:
            return

        self.start = begin
        self.element_type = element_type
        self.count = (end_addr - start_addr) // element_size

    def num_children(self):
        return self.count

    def get_child_index(self, name):
        try:
            if name.startswith("[") and name.endswith("]"):
                return int(name[1:-1])
        except ValueError:
            pass
        return -1

    def get_child_at_index(self, index):
        if self.start is None or index < 0 or index >= self.count:
            return None

        address = (
            self.start.GetValueAsUnsigned()
            + index * self.element_type.GetByteSize()
        )

        return self.valobj.CreateValueFromAddress(
            f"[{index}]", address, self.element_type
        )

    def has_children(self):
        return self.count > 0


def __lldb_init_module(debugger, internal_dict):
    debugger.HandleCommand(
        'type synthetic add -x "^std::__1::vector<.+>$" '
        '-l libcxx_vector.VectorProvider'
    )