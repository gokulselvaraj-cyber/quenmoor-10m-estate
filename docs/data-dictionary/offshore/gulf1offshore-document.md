# Gulf1Offshore Document

Every change to a gulf1offshore document is written to the audit table with the user id and a timestamp.
The gulf1offshore document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created by | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
