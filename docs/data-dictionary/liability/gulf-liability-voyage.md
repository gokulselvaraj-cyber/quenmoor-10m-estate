# Gulf Liability Voyage

Finance reconciles the gulf liability voyage totals against the ledger at the end of each period.
The gulf liability voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
