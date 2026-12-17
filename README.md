# מעבדה בתכנות מערכות

עבודות בשפת C מהקורס מעבדה בתכנות מערכות.

## ממ"ן 11

- [`maman-11/palindrome`](maman-11/palindrome) — בדיקה אם מחרוזת היא פלינדרום, תוך התעלמות מרווחים.
- [`maman-11/count_zero_bits`](maman-11/count_zero_bits) — ספירת ביטי האפס במספר שלם ללא סימן.

## ממ"ן 12

- [`maman-12/magic`](maman-12/magic) — קריאת מטריצה ריבועית מהקלט בהקצאה דינמית ובדיקה אם היא ריבוע קסם (magic square).

## ממ"ן 22

- [`maman-22/mymat`](maman-22/mymat) — מחשבון מטריצות אינטראקטיבי למטריצות 4×4, עם פקודות כמו `read_mat`, `print_mat`, `add_mat`, `sub_mat`, `mul_mat`, `mul_scalar`, `trans_mat` ו־`stop`.

## numbers (23)

- [`numbers-23`](numbers-23) — קריאת מספרים מקובץ קלט וכתיבת שמותיהם באנגלית לקובץ פלט. אפשר גם להריץ בלי ארגומנטים ולקרוא מהקלט הסטנדרטי, או עם ארגומנט אחד לקובץ קלט בלבד.

## פרויקט סיום (ממ"ן 14) — אסמבלר

- [`final-project-assembler`](final-project-assembler) — אסמבלר דו־שלבי (two-pass assembler) בשפת C, שנכתב במשותף על ידי עידו וקנין ועידו בונקר. האסמבלר קורא קבצי אסמבלי (`.as`) עם תוויות, מקרואים והוראות הנחיה, ומפיק קובצי מכונה (`.ob`), כניסות (`.ent`) וחיצוניים (`.ext`). בתיקייה `tests` יש קבצי בדיקה עם הפלטים הצפויים, וב־`failedTests` קבצים שמדגימים טיפול בשגיאות.

```sh
cd final-project-assembler
make
./assembler tests/program1
```

## בנייה והרצה

בכל תיקיית תוכנית יש `makefile`:

```sh
make
./palindrome        # או ./count_zero_bits, לפי התיקייה
./numbers input_example1 output.txt
```
