def input_temperature(temp_str: str) -> int:
    return int(temp_str)


def test_temperature() -> None:
    print(f"Input data is '{temp_str}'")
    try:
        print(f"Temperature is now {input_temperature(temp_str)}°C")
    except ValueError as e:
        print("Caught input_temperature error:", e)


if __name__ == "__main__":
    print("=== Garden Temperature ===")
    print()
    temp_str = "25"
    test_temperature()
    print()
    temp_str = "abc"
    test_temperature()
    print()
    print("All tests completed - program didn't crash!")
