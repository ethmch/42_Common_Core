class Plant:
    def __init__(self, name: str, height: float, days: int,
                 growth_rate: float) -> None:
        self.name = name.capitalize()
        self.height = height
        self.days = days
        self.growth_rate = growth_rate

    def show(self) -> None:
        print(f"{self.name}: {round(self.height, 1)}cm, {self.days} days old")

    def grow(self) -> None:
        self.height += self.growth_rate

    def age(self) -> None:
        self.days += 1


if __name__ == "__main__":
    print("=== Plant Factory Output ===")
    plants = [
        Plant("rose", 25.0, 30, 0.8),
        Plant("oak", 200.0, 365, 10),
        Plant("cactus", 5.0, 90, 0.5),
        Plant("sunflower", 80.0, 45, 0.2),
        Plant("fern", 15.0, 120, 0.7),
    ]
    for plant in plants:
        print("Created:", end=" ")
        plant.show()
