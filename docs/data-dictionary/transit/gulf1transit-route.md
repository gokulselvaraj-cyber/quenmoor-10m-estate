# Gulf1Transit Route

Finance reconciles the gulf1transit route totals against the ledger at the end of each period.
Every change to a gulf1transit route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| country code | code | 2 |
| approved flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| created ts | ts | 26 |

Owner: Operations team.
