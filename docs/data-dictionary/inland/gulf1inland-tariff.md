# Gulf1Inland Tariff

The gulf1inland tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Claims team.
