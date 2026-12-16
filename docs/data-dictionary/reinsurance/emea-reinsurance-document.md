# Emea Reinsurance Document

Finance reconciles the emea reinsurance document totals against the ledger at the end of each period.
The emea reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Finance team.
