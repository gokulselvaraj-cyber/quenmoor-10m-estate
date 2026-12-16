# Baltic1Cargo Premium

Finance reconciles the baltic1cargo premium totals against the ledger at the end of each period.
The baltic1cargo premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| broker ref | str | 14 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Finance team.
