# Apac1Project Incident

The apac1project incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1project incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Finance team.
