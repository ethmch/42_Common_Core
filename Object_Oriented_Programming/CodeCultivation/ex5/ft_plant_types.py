class Plant:
    def __init__(self, name: str, height: float, days: int,
                 growth_rate: float) -> None:
        self.name = name
        if height >= 0:
            self._height = height
        else:
            print(f"{self.name.capitalize()}:", end=" ")
            print("Error, height can't be negative")
            self._height = 0.0
        if days >= 0:
            self._days = days
        else:
            print(f"{self.name.capitalize()}: Error, age can't be negative")
            self._days = 0
        if growth_rate >= 0:
            self._growth_rate = growth_rate
        else:
            print(f"{self.name.capitalize()}:", end=" ")
            print("Error, growth rate can't be negative")
            self._growth_rate = 0.0

    def show(self) -> None:
        print(f"{self.name.capitalize()}: {self._height:.1f}cm,", end=" ")
        print(f"{self._days} days old")

    def grow(self) -> None:
        self._height += self._growth_rate

    def age(self) -> None:
        self._days += 1

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._days

    def set_height(self, height: float) -> None:
        if height < 0:
            print(f"{self.name.capitalize()}:", end=" ")
            print("Error, height can't be negative")
            print("Height update rejected")
        else:
            self._height = height
            print(f"Height updated: {self._height:.0f}cm")

    def set_age(self, days: int) -> None:
        if days < 0:
            print(f"{self.name.capitalize()}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._days = days
            print(f"Age updated: {self._days} days")


class Flower(Plant):
    def __init__(self, name: str, height: float, days: int,
                 color: str, growth_rate: float) -> None:
        super().__init__(name, height, days, growth_rate)
        self.color = color

    def show(self) -> None:
        super().show()
        print(f"Color: {self.color}")

    def bloom(self) -> None:
        print(f"[asking the {self.name} to bloom]")
        self.show()
        print(f"{self.name.capitalize()} is blooming beautifully!")


class Tree(Plant):
    def __init__(self, name: str, height: float, days: int,
                 trunk_diameter: float, growth_rate: float) -> None:
        super().__init__(name, height, days, growth_rate)
        self.trunk_diameter = trunk_diameter

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self.trunk_diameter:.1f}cm")

    def produce_shade(self) -> None:
        print(f"[asking the {self.name} to produce shade]")
        print(f"Tree {self.name.capitalize()} now produces a shade", end=" ")
        print(f"of {self._height}cm long and {self.trunk_diameter}cm wide.")


class Vegetable(Plant):
    def __init__(self, name: str, height: float, days: int,
                 harvest_season: str, growth_rate: float) -> None:
        super().__init__(name, height, days, growth_rate)
        self.harvest_season = harvest_season
        self.nutritional_value: float = 0.0

    def show(self) -> None:
        super().show()
        print(f"Harvest season: {self.harvest_season.capitalize()}")
        print(f"Nutritional value: {round(self.nutritional_value)}")

    def grow(self) -> None:
        super().grow()
        self.nutritional_value += 0.5

    def age(self) -> None:
        super().age()
        self.nutritional_value += 0.5


if __name__ == "__main__":
    print("=== Garden Plant Types ===")
    print("=== Flower")
    rose = Flower("rose", 15.0, 10, "red", 0.8)
    oak = Tree("oak", 200.0, 365, 5.0, 2.0)
    tomato = Vegetable("tomato", 5.0, 10, "april", 2.1)
    rose.show()
    print(f"{rose.name.capitalize()} has not bloomed yet")
    rose.bloom()
    print()
    print("=== Tree")
    oak.show()
    oak.produce_shade()
    print()
    print("=== Vegetable")
    tomato.show()
    print(f"[make {tomato.name} grow and age for 20 days]")
    for _ in range(1, 21):
        tomato.age()
        tomato.grow()
    tomato.show()
