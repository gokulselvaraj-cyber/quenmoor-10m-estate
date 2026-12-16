# Nordic1Marine Container

Every change to a nordic1marine container is written to the audit table with the user id and a timestamp.
The nordic1marine container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Finance team.
