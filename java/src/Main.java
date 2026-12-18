import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Main {
    public static void main(String[] args) {
        System.out.println("ЛР 7. Контейнеры, алгоритмы и лямбда-функции. Java");

        System.out.println("\n1. Контейнеры (массив, ArrayList, LinkedList, TreeMap, subList)");
        // Участки и вокзалы в одном списке BaseProperty
        Property street = new Property("Арбат", 200, 20);
        RailwayStation station = new RailwayStation("Рижский вокзал", 200, 25);
        List<BaseProperty> board = new ArrayList<>(List.of(new Property("Тверская", 220, 22), street, station));

        TreeMap<Integer, Player> players = new TreeMap<>();
        players.put(1, new Player(1, "Алексей", 600));
        players.put(2, new Player(2, "Игорь", 350));
        players.put(3, new Player(3, "Марк", 250));

        LinkedList<Integer> turnOrder = new LinkedList<>(List.of(1, 2, 3));
        turnOrder.addLast(turnOrder.removeFirst());

        System.out.println("Первые две клетки (subList):");
        board.subList(0, 2).forEach(Main::printValue);
        System.out.println("Таблица множителей аренды (int[]) — расчёт в разделе 6");

        System.out.println("\n2. Алгоритмы");
        // Удаляем ID игрока как значение из очереди
        int leavingPlayerId = 3;
        if (turnOrder.contains(leavingPlayerId)) {
            System.out.println("Найден в очереди (contains): " + players.get(leavingPlayerId).getName());
        }
        turnOrder.remove(Integer.valueOf(leavingPlayerId));
        System.out.print("Очередь после хода Алексея и выхода Марка (remove):");
        turnOrder.forEach(playerId -> System.out.print(" " + players.get(playerId).getName()));
        System.out.println();

        Comparator<BaseProperty> byPrice = Comparator.comparingInt(property -> property.getPrice());
        BaseProperty cheapest = Collections.min(board, byPrice);
        BaseProperty mostExpensive = Collections.max(board, byPrice);
        System.out.println("Минимальная цена (min): " + cheapest.getName() + " - " + cheapest.getPrice());
        System.out.println("Максимальная цена (max): " + mostExpensive.getName() + " - " + mostExpensive.getPrice());

        board.stream()
                .filter(property -> property.getName().equals("Арбат"))
                .findFirst()
                .ifPresent(property -> System.out.println("Найден по названию (findFirst): " + property));

        // Копируем ссылки и сортируем копию списка по цене
        List<BaseProperty> sortedProperties = new ArrayList<>(board);
        sortedProperties.sort(byPrice);
        System.out.println("Копия списка по возрастанию цены (ArrayList, sort):");
        sortedProperties.forEach(Main::printValue);

        int limit = 210;
        Predicate<BaseProperty> fitsLimit = property -> !property.isOwned() && property.getPrice() <= limit;
        // limit = 230; // Если раскомментировать, захват limit перестанет компилироваться

        // Изменяемая подборка для последующего removeIf
        List<BaseProperty> offers = new ArrayList<>(board.stream().filter(fitsLimit).toList());
        int offersBeforePurchase = offers.size();
        System.out.println("Свободные объекты по цене не выше " + limit + " (filter, toList):");
        offers.forEach(Main::printValue);
        System.out.println("Есть хотя бы одно предложение (anyMatch): " + board.stream().anyMatch(fitsLimit));

        Player owner = players.get(1);
        owner.buyProperty(street);
        offers.removeIf(property -> property.isOwned());
        System.out.println("Предложения после покупки Арбата (removeIf): " + offers.size());

        System.out.println("Свободные клетки после покупки (filter, map):");
        board.stream()
                .filter(property -> !property.isOwned())
                .map(property -> property.getName())
                .forEach(Main::printValue);

        System.out.println("\n3. sealed interface, record и switch");
        PropertyAction.print(new PropertyAction.Purchase(owner.getId(), street.getName(), new Money(street.getPrice())));

        int rentBeforeBuilding = street.calcRent();
        street.build();
        RentCalculator<Property> calculator = new RentCalculator<>(rent -> rent);
        int regularRent = calculator.calculate(street);
        Player payer = players.get(2);
        payer.pay(regularRent);
        owner.receive(regularRent);
        PropertyAction.print(new PropertyAction.RentPayment(payer.getId(), street.getOwnerId(), new Money(regularRent)));

        owner.buyProperty(station);
        owner.mortgageProperty(station);
        PropertyAction.print(new PropertyAction.Mortgage(owner.getId(), station.getName(),
                new Money(station.getMortgageValue())));

        System.out.println("\n4. Лямбда-функции в алгоритмах");
        List<Money> prices = board.stream().map(property -> new Money(property.getPrice())).toList();
        System.out.println("Цены клеток (map):");
        prices.forEach(Main::printValue);

        System.out.println("\n5. Захват переменных");
        System.out.println("Предложения до покупки при захваченном лимите " + limit + ": " + offersBeforePurchase);
        System.out.println("Присваивание limit = 230 приведёт к ошибке компиляции (см. комментарий в коде)");
        System.out.println("Захват this — недвижимость Алексея (getPropertyCount): " + owner.getPropertyCount());

        System.out.println("\n6. Правило аренды в поле Function<Integer, Integer>");
        System.out.println("Аренда до и после застройки (int[]): " + rentBeforeBuilding + " -> " + regularRent);
        System.out.println("Обычное правило: " + regularRent);
        calculator.setPolicy(rent -> rent * 2);
        System.out.println("Двойное правило: " + calculator.calculate(street));

        System.out.println("\n7. Обобщённый метод (вывод Money и Property)");
        printValue(new Money(street.getPrice()));
        printValue(street);
    }

    private static <T> void printValue(T value) {
        System.out.println("  " + value);
    }
}
