# Iberia Hull Vessel

The iberia hull vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia hull vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |

Owner: Finance team.
