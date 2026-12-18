import java.util.function.Function;

public final class RentCalculator<T extends Rentable> {
    private Function<Integer, Integer> policy;

    public RentCalculator(Function<Integer, Integer> policy) {
        setPolicy(policy);
    }

    public void setPolicy(Function<Integer, Integer> policy) {
        if (policy == null) {
            throw new IllegalArgumentException("Правило расчёта аренды не задано");
        }
        this.policy = policy;
    }

    public int calculate(T property) {
        return policy.apply(property.calcRent());
    }

    // Разовое правило доступно коду из того же пакета
    int calculate(T property, RentPolicy oneTimePolicy) {
        return oneTimePolicy.apply(property.calcRent());
    }

    public <U extends Rentable> long calculateTotal(T first, U second) {
        return (long) calculate(first) + policy.apply(second.calcRent());
    }
}
