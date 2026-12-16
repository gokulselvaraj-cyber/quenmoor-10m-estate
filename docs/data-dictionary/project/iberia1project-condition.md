# Iberia1Project Condition

The nightly batch picks up open iberia1project condition records and carries them into the bordereau extract.
The iberia1project condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Operations team.
