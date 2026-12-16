# Levant2Project Statement

The levant2project statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2project statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Claims team.
