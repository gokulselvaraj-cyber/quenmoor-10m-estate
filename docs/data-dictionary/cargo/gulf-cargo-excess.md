# Gulf Cargo Excess

Finance reconciles the gulf cargo excess totals against the ledger at the end of each period.
The gulf cargo excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
