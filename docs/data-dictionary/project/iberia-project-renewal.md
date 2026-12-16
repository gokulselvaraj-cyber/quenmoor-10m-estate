# Iberia Project Renewal

Finance reconciles the iberia project renewal totals against the ledger at the end of each period.
The iberia project renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
