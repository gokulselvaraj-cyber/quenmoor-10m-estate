# Nordic Reinsurance Tariff

The nordic reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic reinsurance tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Finance team.
