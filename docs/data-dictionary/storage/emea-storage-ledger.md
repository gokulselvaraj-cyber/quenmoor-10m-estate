# Emea Storage Ledger

The emea storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Underwriting team.
