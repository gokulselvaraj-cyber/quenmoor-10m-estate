# Emea Cargo Ledger

Underwriting authority limits apply to the emea cargo ledger; amounts above the limit go to a referral queue.
The emea cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
