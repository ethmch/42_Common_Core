class Plant:
    def __init__(self, name: str, height: float, days: int,
                 growth_rate: float) -> None:
        self.name = name.capitalize()
        if height >= 0:
            self._height = height
        else:
            print(f"{self.name}: Error, height can't be negative")
            self._height = 0.0
        if days >= 0:
            self._days = days
        else:
            print(f"{self.name}: Error, age can't be negative")
            self._days = 0
        if growth_rate >= 0:
            self._growth_rate = growth_rate
        else:
            print(f"{self.name}: Error, growth rate can't be negative")
            self._growth_rate = 0.0

    def show(self) -> None:
        print(f"{self.name}: {self._height:.1f}cm, {self._days} days old")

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
            print(f"{self.name}: Error, height can't be negative")
            print("Height update rejected")
        else:
            self._height = height
            print(f"Height updated: {self._height:.0f}cm")

    def set_age(self, days: int) -> None:
        if days < 0:
            print(f"{self.name}: Error, age can't be negative")
            print("Age update rejected")
        else:
            self._days = days
            print(f"Age updated: {self._days} days")


if __name__ == "__main__":
    print("=== Garden Security System ===")
    rose = Plant("rose", 15.0, 10, 0.8)
    print("Plant created:", end=" ")
    rose.show()
    print()
    rose.set_height(25.0)
    rose.set_age(30)
    print()
    rose.set_height(-1)
    rose.set_age(-1)
    print("\nCurrent state:", end=" ")
    rose.show()
