# Gulf1Project Clause

Finance reconciles the gulf1project clause totals against the ledger at the end of each period.
The gulf1project clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| line count | int | 5 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Finance team.
