"""Exploratory Data Analysis on the Wine dataset (built into scikit-learn)."""
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.datasets import load_wine

OUT = Path("plots")
OUT.mkdir(exist_ok=True)

data = load_wine(as_frame=True)
df = data.frame
df["target"] = df["target"].map(dict(enumerate(data.target_names)))

print(df.shape)
print(df.info())
print(df.describe().T)
print("Missing values:", df.isna().sum().sum())
print(df["target"].value_counts())

# 1. Class distribution
plt.figure(figsize=(5, 4))
sns.countplot(data=df, x="target")
plt.title("Wine class distribution")
plt.savefig(OUT / "class_distribution.png", dpi=120, bbox_inches="tight")
plt.close()

# 2. Correlation heatmap
plt.figure(figsize=(10, 8))
sns.heatmap(df.drop(columns="target").corr(), cmap="coolwarm", center=0)
plt.title("Feature correlation")
plt.savefig(OUT / "correlation_heatmap.png", dpi=120, bbox_inches="tight")
plt.close()

# 3. Feature vs class
plt.figure(figsize=(6, 4))
sns.boxplot(data=df, x="target", y="alcohol")
plt.title("Alcohol content by class")
plt.savefig(OUT / "alcohol_boxplot.png", dpi=120, bbox_inches="tight")
plt.close()

print("Plots saved in ./plots")
