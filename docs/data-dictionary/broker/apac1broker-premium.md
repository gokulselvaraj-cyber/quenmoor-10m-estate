# Apac1Broker Premium

The apac1broker premium is created when the broker binds cover and is closed once the final settlement is posted.
The apac1broker premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| line count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
