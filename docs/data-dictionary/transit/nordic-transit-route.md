# Nordic Transit Route

Every change to a nordic transit route is written to the audit table with the user id and a timestamp.
Every change to a nordic transit route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Finance team.
