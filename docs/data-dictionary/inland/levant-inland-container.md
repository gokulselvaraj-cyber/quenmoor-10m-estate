# Levant Inland Container

The levant inland container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant inland container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| container count | int | 5 |
| status code | code | 3 |
| voyage ref | str | 16 |
| insured name | str | 60 |

Owner: Claims team.
