# Amer1Liability Currency

Finance reconciles the amer1liability currency totals against the ledger at the end of each period.
The amer1liability currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Underwriting team.
