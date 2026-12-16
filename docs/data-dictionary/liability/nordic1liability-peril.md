# Nordic1Liability Peril

The nordic1liability peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| created by | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |

Owner: Underwriting team.
