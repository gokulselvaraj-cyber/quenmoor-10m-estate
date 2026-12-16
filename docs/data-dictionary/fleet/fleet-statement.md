# Fleet Statement

The fleet statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Claims team.
