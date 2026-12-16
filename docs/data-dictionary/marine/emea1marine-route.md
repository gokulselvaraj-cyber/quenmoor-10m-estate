# Emea1Marine Route

The emea1marine route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1marine route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Claims team.
