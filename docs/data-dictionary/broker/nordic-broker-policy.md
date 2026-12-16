# Nordic Broker Policy

Finance reconciles the nordic broker policy totals against the ledger at the end of each period.
The nordic broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Claims team.
