# Emea2Hull Reserve

The emea2hull reserve is created when the broker binds cover and is closed once the final settlement is posted.
The emea2hull reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
