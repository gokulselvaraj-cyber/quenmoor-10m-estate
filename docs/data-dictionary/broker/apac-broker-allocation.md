# Apac Broker Allocation

The apac broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac broker allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Operations team.
