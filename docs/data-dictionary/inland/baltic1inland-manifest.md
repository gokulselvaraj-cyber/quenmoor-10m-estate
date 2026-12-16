# Baltic1Inland Manifest

The baltic1inland manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1inland manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
