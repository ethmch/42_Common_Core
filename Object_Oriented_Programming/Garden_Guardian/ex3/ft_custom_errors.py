class GardenError(Exception):
    def __init__(self, message: str = "Unknown garden error") -> None:
        super().__init__(message)


class PlantError(GardenError):
    def __init__(self, message: str = "Unknown plant error") -> None:
        super().__init__(message)


class WaterError(GardenError):
    def __init__(self, message: str = "Unknown water error") -> None:
        super().__init__(message)


def plant_health(name: str, health: int) -> None:
    if health < 20:
        raise PlantError(f"The {name} plant is wilting!")


def water_level(water: int) -> None:
    if water < 40:
        raise WaterError("Not enough water in the tank!")


def test_plant_error() -> None:
    print("Testing PlantError...")
    try:
        plant_health("tomato", 10)
    except PlantError as e:
        print(f"Caught PlantError: {e}")


def test_water_error() -> None:
    print("Testing WaterError...")
    try:
        water_level(35)
    except WaterError as e:
        print(f"Caught WaterError: {e}")


def test_garden_error() -> None:
    print("Testing catching all garden errors...")
    try:
        plant_health("tomato", 10)
    except GardenError as e:
        print(f"Caught GardenError: {e}")
    try:
        water_level(35)
    except GardenError as e:
        print(f"Caught GardenError: {e}")


if __name__ == "__main__":
    print("=== Custom Garden Errors Demo ===")
    print()
    test_plant_error()
    print()
    test_water_error()
    print()
    test_garden_error()
    print()
    print("All custom error types work correctly!")
