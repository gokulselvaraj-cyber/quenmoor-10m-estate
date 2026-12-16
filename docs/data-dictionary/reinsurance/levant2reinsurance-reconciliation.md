# Levant2Reinsurance Reconciliation

Underwriting authority limits apply to the levant2reinsurance reconciliation; amounts above the limit go to a referral queue.
The levant2reinsurance reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
