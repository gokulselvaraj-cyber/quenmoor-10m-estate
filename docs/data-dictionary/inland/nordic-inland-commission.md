# Nordic Inland Commission

The nordic inland commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic inland commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
