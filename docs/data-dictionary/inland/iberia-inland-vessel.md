# Iberia Inland Vessel

Finance reconciles the iberia inland vessel totals against the ledger at the end of each period.
The iberia inland vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
