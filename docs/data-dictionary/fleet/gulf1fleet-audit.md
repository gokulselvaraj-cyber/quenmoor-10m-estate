# Gulf1Fleet Audit

The gulf1fleet audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1fleet audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| peril code | code | 4 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
