# Baltic Hull Incident

The baltic hull incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Finance team.
