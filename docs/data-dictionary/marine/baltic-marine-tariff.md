# Baltic Marine Tariff

Finance reconciles the baltic marine tariff totals against the ledger at the end of each period.
The baltic marine tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Claims team.
