# Transit Port

Finance reconciles the transit port totals against the ledger at the end of each period.
The transit port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Finance team.
