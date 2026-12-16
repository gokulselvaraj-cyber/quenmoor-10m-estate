# Gulf1Reinsurance Ledger

The gulf1reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1reinsurance ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
