# Iberia Transit Statement

Every change to a iberia transit statement is written to the audit table with the user id and a timestamp.
The iberia transit statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Claims team.
