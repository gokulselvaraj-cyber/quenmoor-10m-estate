# Baltic1Cargo Recovery

Finance reconciles the baltic1cargo recovery totals against the ledger at the end of each period.
The baltic1cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.
