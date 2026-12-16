# Amer1Cargo Currency

The amer1cargo currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1cargo currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| line count | int | 5 |
| priority | int | 3 |
| vessel name | str | 40 |

Owner: Finance team.
