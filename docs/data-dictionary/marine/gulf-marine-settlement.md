# Gulf Marine Settlement

The nightly batch picks up open gulf marine settlement records and carries them into the bordereau extract.
Finance reconciles the gulf marine settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Operations team.
