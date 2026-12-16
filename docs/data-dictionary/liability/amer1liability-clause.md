# Amer1Liability Clause

The amer1liability clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1liability clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Finance team.
