# Nordic Project Commission

The nordic project commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic project commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
