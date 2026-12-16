# Gulf Hull Slip

The gulf hull slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf hull slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Finance team.
