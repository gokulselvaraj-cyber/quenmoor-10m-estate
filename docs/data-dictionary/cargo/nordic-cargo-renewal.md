# Nordic Cargo Renewal

Finance reconciles the nordic cargo renewal totals against the ledger at the end of each period.
The nordic cargo renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Operations team.
