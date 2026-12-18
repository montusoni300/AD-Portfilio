"""Spam vs Ham message classifier using TF-IDF + Naive Bayes."""
from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.metrics import accuracy_score
from sklearn.model_selection import train_test_split
from sklearn.naive_bayes import MultinomialNB
from sklearn.pipeline import make_pipeline

spam = [
    "Win a free iPhone now, click here", "Congratulations! You won 10000 rupees",
    "Claim your free prize today", "Urgent: your account is blocked, verify now",
    "Get cheap loans instantly, no documents", "You have been selected for a cash reward",
    "Free recharge offer, limited time only", "Earn money from home, apply now",
    "Lottery winner! Send your bank details", "Exclusive offer, buy one get one free",
]
ham = [
    "Are we meeting for the project tomorrow?", "Please send me the assignment notes",
    "Lunch at 1 pm in the canteen?", "Happy birthday! Have a great day",
    "The lab test is rescheduled to Friday", "Can you share the python notebook?",
    "I will call you after the lecture", "Don't forget to submit the record file",
    "Let's study together for the maths exam", "Mom said dinner is ready",
]
texts = spam + ham
labels = [1] * len(spam) + [0] * len(ham)

X_train, X_test, y_train, y_test = train_test_split(
    texts, labels, test_size=0.3, random_state=7, stratify=labels
)
model = make_pipeline(TfidfVectorizer(stop_words="english"), MultinomialNB())
model.fit(X_train, y_train)
print("Accuracy:", accuracy_score(y_test, model.predict(X_test)))

for msg in ["Free cash prize, click now", "Can we meet for the DSA class?"]:
    label = "SPAM" if model.predict([msg])[0] else "HAM"
    print(f"{msg!r} -> {label}")
