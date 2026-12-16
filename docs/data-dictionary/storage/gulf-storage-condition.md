# Gulf Storage Condition

The gulf storage condition is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| tax amount | dec | 13 |
| country code | code | 2 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Finance team.
