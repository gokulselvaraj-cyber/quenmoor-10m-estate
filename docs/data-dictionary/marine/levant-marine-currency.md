# Levant Marine Currency

Finance reconciles the levant marine currency totals against the ledger at the end of each period.
The levant marine currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| remarks | str | 120 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
