# Levant2Fleet Condition

The levant2fleet condition is created when the broker binds cover and is closed once the final settlement is posted.
The levant2fleet condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Underwriting team.
