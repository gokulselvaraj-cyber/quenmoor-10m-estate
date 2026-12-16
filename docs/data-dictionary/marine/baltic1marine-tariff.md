# Baltic1Marine Tariff

Finance reconciles the baltic1marine tariff totals against the ledger at the end of each period.
The baltic1marine tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Underwriting team.
