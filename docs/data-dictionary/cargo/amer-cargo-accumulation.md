# Amer Cargo Accumulation

The amer cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Underwriting team.
