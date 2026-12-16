# Baltic1Inland Route

Finance reconciles the baltic1inland route totals against the ledger at the end of each period.
Every change to a baltic1inland route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| status code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
