# Gulf1Project Deductible

The gulf1project deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1project deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.
