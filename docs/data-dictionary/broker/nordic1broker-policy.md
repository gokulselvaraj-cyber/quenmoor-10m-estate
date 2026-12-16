# Nordic1Broker Policy

Finance reconciles the nordic1broker policy totals against the ledger at the end of each period.
The nordic1broker policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Claims team.
