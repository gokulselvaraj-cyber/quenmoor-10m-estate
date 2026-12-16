# Baltic1Hull Accumulation

The baltic1hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Finance team.
