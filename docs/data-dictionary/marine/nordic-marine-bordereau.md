# Nordic Marine Bordereau

The nordic marine bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Finance team.
