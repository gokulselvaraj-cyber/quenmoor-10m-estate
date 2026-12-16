# Gulf Inland Route

The gulf inland route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf inland route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| status code | code | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
