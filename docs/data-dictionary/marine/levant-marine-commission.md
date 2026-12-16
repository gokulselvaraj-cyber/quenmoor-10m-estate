# Levant Marine Commission

The levant marine commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Operations team.
