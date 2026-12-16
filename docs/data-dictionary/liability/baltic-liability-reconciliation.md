# Baltic Liability Reconciliation

Finance reconciles the baltic liability reconciliation totals against the ledger at the end of each period.
The baltic liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Finance team.
