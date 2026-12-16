# Iberia1Project Route

The iberia1project route is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1project route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Finance team.
