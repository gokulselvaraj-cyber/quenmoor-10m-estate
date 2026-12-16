# Iberia Hull Cession

The iberia hull cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Finance team.
