# Amer1Fleet Clause

Finance reconciles the amer1fleet clause totals against the ledger at the end of each period.
The amer1fleet clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
