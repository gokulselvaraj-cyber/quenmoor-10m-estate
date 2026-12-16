# Nordic Fleet Hold

Finance reconciles the nordic fleet hold totals against the ledger at the end of each period.
Every change to a nordic fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
