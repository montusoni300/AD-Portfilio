"""NumPy and Pandas fundamentals with small worked examples."""
import numpy as np
import pandas as pd

# ---------- NumPy ----------
a = np.arange(1, 13).reshape(3, 4)
print("Array:\n", a)
print("Row sums:", a.sum(axis=1))
print("Column means:", a.mean(axis=0))
print("Elements > 6:", a[a > 6])

# ---------- Pandas ----------
df = pd.DataFrame({
    "name": ["Aman", "Riya", "Kabir", "Sneha", "Dev", "Isha"],
    "branch": ["AI-DS", "AI-DS", "CSE", "CSE", "AI-DS", "IT"],
    "marks": [82, 91, 67, 74, 88, 79],
})
print("\nDataFrame:\n", df)
print("\nAverage marks by branch:\n", df.groupby("branch")["marks"].mean())
print("\nTop 3 students:\n", df.sort_values("marks", ascending=False).head(3))
df["grade"] = pd.cut(df["marks"], [0, 70, 85, 100], labels=["C", "B", "A"])
print("\nWith grades:\n", df)
