# Cargo Peril

Finance reconciles the cargo peril totals against the ledger at the end of each period.
The cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| port of loading | str | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Finance team.
