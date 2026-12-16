# Gulf1Cargo Binder

Finance reconciles the gulf1cargo binder totals against the ledger at the end of each period.
The gulf1cargo binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| status code | code | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Underwriting team.
