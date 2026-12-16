# Iberia1Storage Accumulation

The iberia1storage accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1storage accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Finance team.
