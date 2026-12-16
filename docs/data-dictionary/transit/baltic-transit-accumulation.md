# Baltic Transit Accumulation

Finance reconciles the baltic transit accumulation totals against the ledger at the end of each period.
The baltic transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| priority | int | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Claims team.
