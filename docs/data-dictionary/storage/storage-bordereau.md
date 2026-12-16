# Storage Bordereau

The storage bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the storage bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| container count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |

Owner: Finance team.
