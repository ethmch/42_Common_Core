def ft_count_harvest_recursive(i: int = 1, days: int = -1) -> None:
    if days == -1:
        days = int(input("Days until harvest: "))
    print("Day", i)
    if i < days:
        ft_count_harvest_recursive(i + 1, days)
    else:
        print("Harvest time!")
