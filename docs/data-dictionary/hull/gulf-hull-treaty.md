# Gulf Hull Treaty

Every change to a gulf hull treaty is written to the audit table with the user id and a timestamp.
The gulf hull treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Finance team.
