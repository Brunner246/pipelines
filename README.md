# Pitfalls of C++20 Pipelines and Side Effects

C++20 introduced ranges and pipelines, enabling expressive and composable data transformations. However, using pipelines
with side effects can lead to subtle bugs and unexpected behavior.

## 1. Lazy Evaluation

C++20 pipelines (using `std::ranges::views`) are **lazily evaluated**. This means that transformations and filters are
not executed until the resulting range is iterated (e.g., with a loop or `std::ranges::copy`).  
**Pitfall:** Side effects in lambdas (like incrementing counters or printing) will not occur until the pipeline is
actually consumed.

**Example:**

```cpp
auto view = data | std::ranges::views::transform([](int x) {
    std::cout << "Transforming " << x << "\n";
    return x * 2;
});
// No output yet!
for (int v : view) { /* ... */ } // Now side effects happen
```

## 2. Multiple Iterations, Multiple Side Effects

If you iterate over a pipeline multiple times, the side effects in your lambdas will be repeated each time.

**Example:**

```cpp
auto view = data | std::ranges::views::transform([](int x) {
    std::cout << "Transforming " << x << "\n";
    return x * 2;
});
std::ranges::copy(view, std::ostream_iterator<int>(std::cout, " ")); // Side effects
std::ranges::copy(view, std::ostream_iterator<int>(std::cout, " ")); // Side effects again!
```

## 3. Order of Evaluation

The order in which elements are processed is determined by the pipeline structure.  
**Pitfall:** If your side effects depend on a specific order, be aware that filters and transforms are applied in the
order they appear in the pipeline.

**Example:**

```cpp
auto view = data
    | std::ranges::views::filter([](int x) { /* side effect */ })
    | std::ranges::views::transform([](int x) { /* side effect */ });
```

Here, the filter lambda is called before the transform lambda for each element.

## 4. Copying and Moving

Elements passed through the pipeline may be copied or moved, depending on the range and the views used.  
**Pitfall:** If your side effects depend on object identity or mutability, you may see unexpected results.

## 5. Lifetime and Captures

Lambdas with state (e.g., capturing variables by reference) must be used carefully.  
**Pitfall:** If the pipeline outlives the captured variables, you may have dangling references.

## Recommendations

- **Avoid side effects** in pipeline lambdas when possible.
- If you need side effects (e.g., for debugging), ensure you understand when and how often they will occur.
- Prefer pure functions in pipelines for predictable behavior.
- If you need eager evaluation, materialize the result into a container (e.g., `std::vector`).

---

**Summary:**  
C++20 pipelines are powerful, but their lazy and composable nature means side effects can be surprising. Use them with
care, and prefer pure, side-effect-free transformations for clarity and correctness.