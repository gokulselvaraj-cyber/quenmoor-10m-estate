# Nordic1Inland Certificate

Every change to a nordic1inland certificate is written to the audit table with the user id and a timestamp.
The nordic1inland certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| priority | int | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
