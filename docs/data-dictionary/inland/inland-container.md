# Inland Container

Every change to a inland container is written to the audit table with the user id and a timestamp.
The inland container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
