"""Predict a student's exam score from study habits using Linear Regression.
Data is synthetic (generated here) so the project runs anywhere."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_absolute_error, r2_score
from sklearn.model_selection import train_test_split

rng = np.random.default_rng(42)
n = 200
df = pd.DataFrame({
    "hours_studied": rng.uniform(0, 10, n),
    "attendance": rng.uniform(50, 100, n),
    "sleep_hours": rng.uniform(4, 9, n),
})
df["score"] = (
    5 * df["hours_studied"] + 0.3 * df["attendance"] + 1.5 * df["sleep_hours"]
    + rng.normal(0, 4, n)
).clip(0, 100)
df.to_csv("student_scores.csv", index=False)

X, y = df.drop(columns="score"), df["score"]
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=1)

model = LinearRegression().fit(X_train, y_train)
pred = model.predict(X_test)
print("R2 :", round(r2_score(y_test, pred), 3))
print("MAE:", round(mean_absolute_error(y_test, pred), 2))
print("Coefficients:", dict(zip(X.columns, model.coef_.round(2))))

plt.scatter(y_test, pred, alpha=0.7)
plt.plot([0, 100], [0, 100], "r--")
plt.xlabel("Actual score")
plt.ylabel("Predicted score")
plt.title("Actual vs Predicted")
plt.savefig("actual_vs_predicted.png", dpi=120, bbox_inches="tight")

example = pd.DataFrame([[6, 85, 7]], columns=X.columns)
print("Example prediction (6h study, 85% attendance, 7h sleep):",
      round(model.predict(example)[0], 1))
