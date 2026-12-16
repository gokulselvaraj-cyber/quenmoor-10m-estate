# Apac Reinsurance Recovery

The apac reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac reinsurance recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Finance team.
