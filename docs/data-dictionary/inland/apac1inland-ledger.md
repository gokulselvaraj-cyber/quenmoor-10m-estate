# Apac1Inland Ledger

Finance reconciles the apac1inland ledger totals against the ledger at the end of each period.
The apac1inland ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| line count | int | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
