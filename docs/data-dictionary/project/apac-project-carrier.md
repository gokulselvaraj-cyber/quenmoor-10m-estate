# Apac Project Carrier

Finance reconciles the apac project carrier totals against the ledger at the end of each period.
The apac project carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
