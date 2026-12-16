# Apac Inland Clause

Finance reconciles the apac inland clause totals against the ledger at the end of each period.
The apac inland clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Finance team.
