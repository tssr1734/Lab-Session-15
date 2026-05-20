public class ExpenseManager {

    private List<Expense> expenses = new ArrayList<>();

    // BAD: does everything in one method - validation, saving, balance
    public void addExpense(String description, double amount, String category) {
        // duplicate validation (also exists in updateExpense)
        if (amount <= 0) {
            System.out.println("Error: amount must be greater than zero.");
            return;
        }
        if (category == null || category.isEmpty()) {
            System.out.println("Error: category cannot be empty.");
            return;
        }
        if (!category.equals("FOOD") && !category.equals("TRANSPORT") &&
            !category.equals("ENTERTAINMENT") && !category.equals("UTILITIES") &&
            !category.equals("OTHER")) {
            System.out.println("Error: invalid category.");
            return;
        }

        Expense expense = new Expense(description, amount, category);
        expenses.add(expense);
    }

    // BAD: duplicate validation copied from addExpense
    public void updateExpense(int index, String description, double amount, String category) {
        if (amount <= 0) {
            System.out.println("Error: amount must be greater than zero.");
            return;
        }
        if (category == null || category.isEmpty()) {
            System.out.println("Error: category cannot be empty.");
            return;
        }
        if (!category.equals("FOOD") && !category.equals("TRANSPORT") &&
            !category.equals("ENTERTAINMENT") && !category.equals("UTILITIES") &&
            !category.equals("OTHER")) {
            System.out.println("Error: invalid category.");
            return;
        }

        Expense expense = new Expense(description, amount, category);
        expenses.set(index, expense);
    }

    // BAD: balance, filtering, and printing all mixed in one long method
    public void showSummary(String filterCategory) {
        double total = 0;
        System.out.println("Expenses:");
        for (Expense e : expenses) {
            if (filterCategory != null && !e.getCategory().equals(filterCategory)) {
                continue;
            }
            System.out.println(e.getDescription() + " - " + e.getAmount() + " - " + e.getCategory());
            total += e.getAmount();
        }
        System.out.println("Total balance: " + total);
        // more unrelated logic below...
        if (expenses.isEmpty()) {
            System.out.println("No expenses found.");
        }
    }
}