# Apac1Hull Settlement

The apac1hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1hull settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Reinsurance team.
