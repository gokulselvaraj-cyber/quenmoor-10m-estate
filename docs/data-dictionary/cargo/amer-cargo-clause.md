# Amer Cargo Clause

Underwriting authority limits apply to the amer cargo clause; amounts above the limit go to a referral queue.
The amer cargo clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| currency code | code | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Finance team.
