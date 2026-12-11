public sealed interface PropertyAction
        permits PropertyAction.Purchase, PropertyAction.RentPayment, PropertyAction.Mortgage {
    record Purchase(int playerId, String propertyName, Money price) implements PropertyAction {}

    record RentPayment(int payerId, int ownerId, Money amount) implements PropertyAction {}

    record Mortgage(int playerId, String propertyName, Money payout) implements PropertyAction {}

    static void print(PropertyAction action) {
        String text = switch (action) {
            case Purchase purchase -> "[Покупка] Игрок " + purchase.playerId() + ", " + purchase.propertyName()
                    + ", цена " + purchase.price();
            case RentPayment payment -> "[Аренда] Игрок " + payment.payerId() + " заплатил игроку "
                    + payment.ownerId() + ": " + payment.amount();
            case Mortgage mortgage -> "[Залог] Игрок " + mortgage.playerId() + ", " + mortgage.propertyName()
                    + ", выплата банка " + mortgage.payout();
        };
        System.out.println(text);
    }
}
