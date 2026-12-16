# Amer Transit Tariff

The amer transit tariff is created when the broker binds cover and is closed once the final settlement is posted.
The amer transit tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 16 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| country code | code | 2 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
