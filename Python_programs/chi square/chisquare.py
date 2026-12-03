"""
Mini Project: Examination Preparation Preferences
Chi-square goodness-of-fit test (H0: all four methods are equally preferred)
"""
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from scipy.stats import chisquare, chi2
 
ALPHA = 0.05
 
# 1. Load data
df = pd.read_csv("survey_data.csv")
n = len(df)
 
# 2. Descriptive statistics: frequency and percentage
freq = df["preferred_method"].value_counts()
table = pd.DataFrame({"Observed": freq})
table["Percentage"] = (table["Observed"] / n * 100).round(2)
 
# 3. Expected frequencies under H0 (equal distribution)
k = len(table)
table["Expected"] = n / k
print("Frequency table\n", table, "\n")
print("Total students:", n)
print("Min expected frequency:", table["Expected"].min(), "(should be >= 5)\n")
 
# 4. Chi-square goodness-of-fit test
stat, p_value = chisquare(f_obs=table["Observed"], f_exp=table["Expected"])
df_ = k - 1
critical = chi2.ppf(1 - ALPHA, df_)
cohens_w = (stat / n) ** 0.5
 
print(f"Chi-square statistic : {stat:.4f}")
print(f"Degrees of freedom   : {df_}")
print(f"Critical value (5%)  : {critical:.4f}")
print(f"p-value              : {p_value:.4f}")
print(f"Effect size (Cohen w): {cohens_w:.4f}")
 
# 5. Decision
if p_value < ALPHA:
    print("\nDecision: Reject H0. Preferences are NOT equally distributed.")
else:
    print("\nDecision: Fail to reject H0. Preferences are equally distributed.")
 
# 6. Visualization
fig, ax = plt.subplots(figsize=(6.5, 4))
ax.bar(table.index, table["Observed"], color="#4a6fa5", label="Observed")
ax.axhline(table["Expected"].iloc[0], color="red", linestyle="--", label="Expected (equal)")
for i, v in enumerate(table["Observed"]):
    ax.text(i, v + 0.5, str(v), ha="center")
ax.set_xlabel("Preparation method")
ax.set_ylabel("Number of students")
ax.set_title("Observed vs Expected Preferences")
ax.legend()
plt.tight_layout()
plt.savefig("preference_chart.png", dpi=200)
print("\nChart saved: preference_chart.png")
