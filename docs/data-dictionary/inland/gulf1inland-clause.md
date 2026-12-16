# Gulf1Inland Clause

Underwriting authority limits apply to the gulf1inland clause; amounts above the limit go to a referral queue.
The gulf1inland clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| status code | code | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Finance team.
