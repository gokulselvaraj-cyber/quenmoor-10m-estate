# Apac1Inland Coverage

The apac1inland coverage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1inland coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Finance team.
