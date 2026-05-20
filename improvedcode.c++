// ── ValidationStrategy interface ──────────────────────────
public interface ValidationStrategy {
    boolean validate(Expense expense);
    String getErrorMessage();
}

// ── AmountValidationStrategy ───────────────────────────────
public class AmountValidationStrategy implements ValidationStrategy {
    @Override
    public boolean validate(Expense expense) {
        return expense.getAmount() > 0;
    }
    @Override
    public String getErrorMessage() {
        return "Amount must be greater than zero.";
    }
}

// ── CategoryValidationStrategy ─────────────────────────────
public class CategoryValidationStrategy implements ValidationStrategy {
    private static final Set<String> VALID =
        Set.of("FOOD", "TRANSPORT", "ENTERTAINMENT", "UTILITIES", "OTHER");

    @Override
    public boolean validate(Expense expense) {
        return expense.getCategory() != null &&
               VALID.contains(expense.getCategory().name());
    }
    @Override
    public String getErrorMessage() {
        return "Invalid category.";
    }
}

// ── ExpenseService ─────────────────────────────────────────
public class ExpenseService {

    private final ExpenseRepository repository;
    private final List<ValidationStrategy> validators;

    public ExpenseService(ExpenseRepository repository) {
        this.repository = repository;
        this.validators = List.of(
            new AmountValidationStrategy(),
            new CategoryValidationStrategy()
        );
    }

    /** Validates and saves a new expense. */
    public void addExpense(Expense expense) {
        Objects.requireNonNull(expense, "Expense must not be null");
        for (ValidationStrategy v : validators) {
            if (!v.validate(expense)) {
                throw new IllegalArgumentException(v.getErrorMessage());
            }
        }
        repository.save(expense);
    }

    /** Returns the sum of all saved expenses. */
    public double getBalance() {
        return repository.findAll()
                         .stream()
                         .mapToDouble(Expense::getAmount)
                         .sum();
    }

    /** Returns expenses filtered by category. */
    public List<Expense> getByCategory(Category category) {
        Objects.requireNonNull(category, "Category must not be null");
        return repository.findByCategory(category);
    }

    /** Deletes an expense by ID. */
    public void deleteExpense(String id) {
        Objects.requireNonNull(id, "ID must not be null");
        repository.delete(id);
    }
}