# Levant Cargo Reconciliation

The levant cargo reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant cargo reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |

Owner: Claims team.
