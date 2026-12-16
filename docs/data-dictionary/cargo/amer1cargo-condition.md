# Amer1Cargo Condition

Every change to a amer1cargo condition is written to the audit table with the user id and a timestamp.
The amer1cargo condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Claims team.
