# Gulf1Hull Tariff

The gulf1hull tariff is created when the broker binds cover and is closed once the final settlement is posted.
The gulf1hull tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 10 |
| port of discharge | str | 5 |
| container count | int | 5 |
| vessel name | str | 40 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
