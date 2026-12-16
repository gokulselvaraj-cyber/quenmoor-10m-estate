# Nordic Liability Ledger

Finance reconciles the nordic liability ledger totals against the ledger at the end of each period.
The nordic liability ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| country code | code | 2 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Reinsurance team.
