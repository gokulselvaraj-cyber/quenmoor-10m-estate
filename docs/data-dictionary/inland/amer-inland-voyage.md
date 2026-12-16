# Amer Inland Voyage

Every change to a amer inland voyage is written to the audit table with the user id and a timestamp.
The amer inland voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 10 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
