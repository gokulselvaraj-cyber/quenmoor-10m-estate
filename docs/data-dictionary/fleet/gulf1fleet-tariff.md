# Gulf1Fleet Tariff

The gulf1fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
The gulf1fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Finance team.
