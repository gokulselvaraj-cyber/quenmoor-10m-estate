# Fleet Currency

The fleet currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the fleet currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
