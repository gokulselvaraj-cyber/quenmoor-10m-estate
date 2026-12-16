# Nordic Fleet Document

Finance reconciles the nordic fleet document totals against the ledger at the end of each period.
The nordic fleet document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| insured name | str | 60 |
| status code | code | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| effective date | date | 8 |
| priority | int | 3 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
