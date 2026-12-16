# Apac1Fleet Settlement

The apac1fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1fleet settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Finance team.
