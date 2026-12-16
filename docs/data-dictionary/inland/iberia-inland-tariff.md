# Iberia Inland Tariff

The iberia inland tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Reinsurance team.
