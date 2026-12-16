# Liability Reconciliation

Underwriting authority limits apply to the liability reconciliation; amounts above the limit go to a referral queue.
The liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Finance team.
