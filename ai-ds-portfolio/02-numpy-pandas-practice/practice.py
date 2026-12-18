import numpy as np
import pandas as pd

# ---------- NumPy (numbers ki list) ----------
nums = np.array([10, 20, 30, 40, 50])

print("Numbers:", nums)
print("Total:", nums.sum())
print("Average:", nums.mean())
print("30 se bade:", nums[nums > 30])

# ---------- Pandas (table banana) ----------
data = {
    "name":  ["Aman", "Riya", "Kabir", "Sneha"],
    "marks": [82, 91, 67, 74],
}
df = pd.DataFrame(data)

print("\nTable:")
print(df)

# Sabse zyada marks wala student
print("\nTopper:")
print(df[df["marks"] == df["marks"].max()])

# Naya column: pass ya fail
df["result"] = df["marks"].apply(lambda m: "Pass" if m >= 70 else "Fail")
print("\nResult ke saath:")
print(df)
