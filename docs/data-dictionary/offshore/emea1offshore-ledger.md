# Emea1Offshore Ledger

Finance reconciles the emea1offshore ledger totals against the ledger at the end of each period.
The emea1offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Operations team.
