# Levant Marine Recovery

The levant marine recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Reinsurance team.
