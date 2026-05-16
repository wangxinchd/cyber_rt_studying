#!/usr/bin/env python3
# -*- coding: utf-8 -*-

from proto.test_pb2 import Test


def main():
    msg = Test()

    # === 对应 C++ set_bar / set_foo ===
    msg.bar = 42
    msg.foo = "I'm hiber"

    # === Descriptor（类似 GetDescriptor）===
    descriptor = msg.DESCRIPTOR

    print("=== Field Names ===")
    for field in descriptor.fields:
        print(f"Field name: {field.name}")

    # === 获取字段（类似 FindFieldByName）===
    bar_field = descriptor.fields_by_name.get("bar")
    if bar_field:
        # Python 不需要 Reflection 对象，直接 getattr
        bar_val = getattr(msg, bar_field.name)
        print(f"Bar value: {bar_val}")

    foo_field = descriptor.fields_by_name.get("foo")
    if foo_field:
        foo_val = getattr(msg, foo_field.name)
        print(f"Foo value: {foo_val}")


if __name__ == "__main__":
    main()