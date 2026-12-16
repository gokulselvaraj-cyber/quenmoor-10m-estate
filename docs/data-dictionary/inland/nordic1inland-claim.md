# Nordic1Inland Claim

Every change to a nordic1inland claim is written to the audit table with the user id and a timestamp.
Every change to a nordic1inland claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Operations team.
