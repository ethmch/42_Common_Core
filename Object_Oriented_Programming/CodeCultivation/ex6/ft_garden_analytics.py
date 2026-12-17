class Plant:
    class _Stats:
        def __init__(self) -> None:
            self._grow_count = 0
            self._age_count = 0
            self._show_count = 0

        def add_grow(self) -> None:
            self._grow_count += 1

        def add_age(self) -> None:
            self._age_count += 1

        def add_show(self) -> None:
            self._show_count += 1

        def display(self) -> None:
            print(f"Stats: {self._grow_count} grow, "
                  f"{self._age_count} age, "
                  f"{self._show_count} show")

    def __init__(self, name: str, height: float, days: int,
                 growth_rate: float) -> None:
        self.name = name
        self._stats = self._create_stats()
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

    def _create_stats(self) -> "Plant._Stats":
        return Plant._Stats()

    @staticmethod
    def older_than_a_year(days: int) -> bool:
        print(f"Is {days} days more than a year? ->", end=" ")
        return days > 365

    @classmethod
    def create_anonymous(cls) -> "Plant":
        return cls("Unknown plant", 0.0, 0, 0.0)

    def get_stats(self) -> "Plant._Stats":
        return self._stats

    def show(self) -> None:
        self._stats.add_show()
        print(f"{self.name.capitalize()}: {self._height:.1f}cm,", end=" ")
        print(f"{self._days} days old")

    def grow(self) -> None:
        self._stats.add_grow()
        self._height += self._growth_rate

    def age(self, days: int = 1) -> None:
        self._stats.add_age()
        if days >= 0:
            self._days += days
        else:
            print("Error, age can't be negative")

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
        self.bloomed = False

    def show(self) -> None:
        super().show()
        print(f"Color: {self.color}")
        if self.bloomed:
            print(f"{self.name.capitalize()} is blooming beautifully!")
        else:
            print(f"{self.name.capitalize()} has not bloomed yet")

    def bloom(self) -> None:
        self.bloomed = True


class Seed(Flower):
    def __init__(self, name: str, height: float, days: int,
                 color: str, growth_rate: float, seed_count: int) -> None:
        super().__init__(name, height, days, color, growth_rate)
        self.seed_count = seed_count
        self.seeds: int = 0

    def show(self) -> None:
        super().show()
        print(f"Seeds: {self.seeds}")

    def bloom(self) -> None:
        super().bloom()
        self.seeds = self.seed_count


class Tree(Plant):
    class _TreeStats(Plant._Stats):
        def __init__(self) -> None:
            super().__init__()
            self._shade_count = 0

        def add_shade(self) -> None:
            self._shade_count += 1

        def display(self) -> None:
            super().display()
            print(f"{self._shade_count} shade")

    def __init__(self, name: str, height: float, days: int,
                 trunk_diameter: float, growth_rate: float) -> None:
        self._tree_stats = Tree._TreeStats()
        super().__init__(name, height, days, growth_rate)
        self.trunk_diameter = trunk_diameter

    def _create_stats(self) -> "Plant._Stats":
        return self._tree_stats

    def show(self) -> None:
        super().show()
        print(f"Trunk diameter: {self.trunk_diameter:.1f}cm")

    def produce_shade(self) -> None:
        self._tree_stats.add_shade()
        print(f"[asking the {self.name} to produce shade]")
        print(f"Tree {self.name.capitalize()} now produces a shade", end=" ")
        print(f"of {self._height:.1f}cm long and "
              f"{self.trunk_diameter:.1f}cm wide.")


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

    def age(self, days: int = 1) -> None:
        super().age()
        self.nutritional_value += 0.5


def display_stats(plant: Plant) -> None:
    print(f"[statistics for {plant.name.capitalize()}]")
    plant.get_stats().display()


if __name__ == "__main__":
    print("=== Garden statistics ===")
    print("=== Check year-old")
    print(Plant.older_than_a_year(30))
    print(Plant.older_than_a_year(400))
    print()

    print("=== Flower")
    rose = Flower("rose", 15.0, 10, "red", 8.0)
    rose.show()
    display_stats(rose)
    print(f"[asking the {rose.name} to grow and bloom]")
    rose.bloom()
    rose.grow()
    rose.show()
    display_stats(rose)
    print()

    print("=== Tree")
    oak = Tree("oak", 200.0, 365, 5.0, 2.0)
    oak.show()
    display_stats(oak)
    oak.produce_shade()
    display_stats(oak)
    print()

    print("=== Seed")
    sunflower = Seed("sunflower", 80.0, 45, "yellow", 30.0, 42)
    sunflower.show()
    print(f"[make {sunflower.name} grow, age and bloom]")
    sunflower.grow()
    sunflower.age(20)
    sunflower.bloom()
    sunflower.show()
    display_stats(sunflower)
    print()

    print("=== Anonymous")
    unknown_plant = Plant.create_anonymous()
    unknown_plant.show()
    display_stats(unknown_plant)
