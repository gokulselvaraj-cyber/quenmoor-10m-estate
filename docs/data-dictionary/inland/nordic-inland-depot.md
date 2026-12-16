# Nordic Inland Depot

Finance reconciles the nordic inland depot totals against the ledger at the end of each period.
The nordic inland depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
