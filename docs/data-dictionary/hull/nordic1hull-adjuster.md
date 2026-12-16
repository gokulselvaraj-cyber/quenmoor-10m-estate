# Nordic1Hull Adjuster

Every change to a nordic1hull adjuster is written to the audit table with the user id and a timestamp.
Every change to a nordic1hull adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| priority | int | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
