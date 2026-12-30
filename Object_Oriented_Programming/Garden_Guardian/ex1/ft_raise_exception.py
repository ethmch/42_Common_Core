def input_temperature(temp_str: str) -> int:
    temp = int(temp_str)
    if temp > 40:
        raise ValueError(f"{temp}°C is too hot for plants (max 40°C)")
    elif temp < 0:
        raise ValueError(f"{temp}°C is too cold for plants (min 0°C)")
    return temp


def test_temperature() -> None:
    print(f"Input data is '{temp_str}'")
    try:
        print(f"Temperature is now {input_temperature(temp_str)}°C")
    except ValueError as e:
        print("Caught input_temperature error:", e)


if __name__ == "__main__":
    print("=== Garden Temperature Checker ===")
    print()
    temp_str = "25"
    test_temperature()
    print()
    temp_str = "abc"
    test_temperature()
    print()
    temp_str = "100"
    test_temperature()
    print()
    temp_str = "-50"
    test_temperature()
    print()
    print("All tests completed - program didn't crash!")
