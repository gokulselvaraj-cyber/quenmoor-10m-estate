# Storage Renewal

Finance reconciles the storage renewal totals against the ledger at the end of each period.
The storage renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
