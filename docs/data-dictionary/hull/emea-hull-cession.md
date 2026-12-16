# Emea Hull Cession

The emea hull cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea hull cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 10 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
