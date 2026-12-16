# Baltic1Liability Route

The baltic1liability route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1liability route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| priority | int | 3 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Underwriting team.
